import sys, json
sys.path.insert(0, 'tools')
from promote import function_flags
from codegen_grinder import run
sym = sys.argv[1]; extra = [a for a in sys.argv[3:]]
profile, flags = function_flags(sym)
flags = list(flags) + extra
print('flags', flags)
src = open(sys.argv[2]).read()
spec = dict(symbol=sym, compiler='msc700', flags=flags, publics=[sym], sources=[src], max_candidates=1)
tag = 'build/workers/assess/out_' + sys.argv[2].replace('\\','/').split('/')[-1].replace('.c','') + '_' + ''.join(c for c in '_'.join(extra) if c.isalnum())
rep = run(spec, tag)
r = rep['results'][0]
c = r['comparison']
print(c.get('result'), c.get('issues'))
d = c.get('diagnostic') or {}
print({k: d[k] for k in d if k not in ('rows','alignment')} if isinstance(d, dict) else '')
print(r['receipt'].get('stdout','')[-600:])
