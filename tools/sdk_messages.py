"""Verify the SDK common message PAD and retain only the old caption suffix."""
import ast
from common import ROOT, FormatError, identity, read_json

BUNDLE = ('e85544d4d297a20e15cb6b515068f99fd3fc6dcd6b66b1c52a6501658f17d6e0', '7c6d3419d89083e30fa0156f660c6b1b899af5244bb8c10906dd0f095519f19c', '59e70e4bc4eb5ed7ef0ce6924ecb1b73951019c62ae9783aa2140a58e1ed6ed1', 'ec7f361494d0d18584403736aa6238ac5186d6ab067d78bf7014be135f975d3f', '0aa310f6d40a430f924bc20579ddc6bdc353e7d73c8fc872f68d43b2c354d87e')
PADS = set(BUNDLE[:3])
OLD = 'evidence/recovery/promotions/data_data_runtime_caption-e7adc548e3.json'
TAIL = {(10,p) for p in range(0xca5d,0xca60)}


def require(ok, message):
    if not ok:
        raise FormatError(message)


def old_bytes():
    proof = read_json(ROOT / OLD)
    path = ROOT / proof['source']
    require(proof['admitted'] and not proof['verify_only'] and proof['publics'] == ['__caption']
            and proof['receipt']['object_identity']['sha256'] ==
            '45a526008ef20e6c62367f2c972834917415b9a37ec6f0f8edb417cc8d5bfbd1'
            and identity(path) == proof['source_identity'] == proof['receipt']['source_identity']
            and proof['source_identity']['sha256'] ==
            'e7adc548e3ef10afe4220eb0ff6b96512448e98720b23261e07e55bc539298cf',
            'changed historical caption proof')
    part, = proof['comparison']['contributions']
    require(part['original_segment'] == 10 and part['original_offset'] == 0xc6e8
            and part['initialized_ranges'] == [[0,888]] and not part['fixups']
            and part['literal_compared'] == part['literal_equal'] == 888, 'caption extent')
    # The pinned C initializer contains only ordinary ASCII and three-digit
    # octal escapes. All twelve fixed-size fields are filled exactly.
    fields = [ast.literal_eval('b'+line.strip().rstrip(',')) for line in path.read_text().splitlines()
              if line.strip().startswith('"')]
    require(list(map(len,fields)) == [80]*11+[8], 'caption field lengths')
    return {(10,0xc6e8+i):(v,False) for i,v in enumerate(b''.join(fields))}


def preserve_tail(audit, ledger, retired, new):
    require(retired == old_bytes() and retired.keys()-new.keys() == TAIL, 'unexpected message replacement')
    record = dict(proof=OLD, source_range=[10,0xc6e8,0xca60], retained=[10,0xca5d,0xca60],
                  common=[10,0xca5a,0xca5c], members=list(BUNDLE))
    ledger['message_suffix'] = audit['message_suffix'] = record
    new.update({k:retired[k] for k in TAIL})


def fold(measured, symbols, recovery):
    record = recovery['message_suffix']
    require('__caption' not in recovery['targets'] and record['proof']==OLD
            and record['source_range']==[10,0xc6e8,0xca60] and record['retained']==[10,0xca5d,0xca60]
            and record['common']==[10,0xca5a,0xca5c] and record['members']==list(BUNDLE)
            and set(BUNDLE)<=measured.keys(), 'incomplete SDK caption exchange')
    for name, addr in [('__caption',0xc6e8),('_edata',0xca60)]:
        require([(s['number'],p['offset']) for s in symbols['segments'] for p in s['symbols']
                 if p['name']==name]==[(10,addr)], 'caption boundary')
    old = old_bytes()
    covered = {}
    common = {(10,0xca5a),(10,0xca5b)}
    cuts = {}
    for digest in BUNDLE:
        mod, cmp, placed = measured[digest]
        require(mod['sha256']==digest and not cmp['issues'], 'SDK identity or comparison drift')
        if digest in PADS:
            pad, = [s for s in mod['segments'] if s['name']=='PAD']
            part, = [c for c in cmp['contributions'] if c['segment_index']==pad['index']]
            require(pad['combine']==6 and pad['class']=='MSG' and pad['length']==2
                    and pad['initialized_ranges']==[[0,2]] and pad['data_hex']=='ffff'
                    and any(g['name']=='DGROUP' and pad['index'] in g['segments'] for g in mod['groups'])
                    and (part['original_segment'],part['original_offset'])==(10,0xca5a)
                    and part['length']==2 and not part['fixups']
                    and all(placed.get(k)==(255,False) for k in common), 'invalid common PAD')
            if digest != BUNDLE[0]:
                cuts[digest] = common
        for key in old.keys() & placed.keys():
            require(placed[key]==old[key], 'changed caption byte or loader role')
            if key not in cuts.get(digest,()):
                require(key not in covered, 'unexpected duplicate message byte')
                covered[key] = digest
    require(old.keys()-covered.keys()==TAIL and all(old[k]==(0,False) for k in TAIL),
            'caption suffix changed')
    return cuts, {k:old[k] for k in TAIL}
