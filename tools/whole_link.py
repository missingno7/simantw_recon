"""Build from admitted objects in tracked order. Admit or replay the complete recipe and report every difference."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

from common import ROOT, FormatError, fixture, identity, read_json, sha256, write_json
import link_lane
import ne
import rc31

SPEC = ROOT / 'layout/whole-link.json'
SOURCE = ROOT / 'src/whole'
LIBRARIES = {
    'CRT.LIB': 'toolchain/sdk300/CLIB/LLIBCW.LIB',
    'FP.LIB': 'toolchain/sdk300/CLIB/LLIBFPW.LIB',
    'HELP.LIB': 'toolchain/sdk300/CLIB/LIBH.LIB',
    'WIN.LIB': 'toolchain/sdk300/WLIB/LIBW.LIB',
}
OPTIONS = 'GAME.DEF /NOD /MAP /PACKCODE /PACKDATA /ALIGN:512 /NOI /FARCALLTRANSLATION /INFORMATION /NOPACKFUNCTIONS;'


def require(ok, message):
    if not ok:
        raise FormatError(message)


def order(spec, response):
    slots = list(spec['slots'])
    require(slots and len({name.upper() for name in slots}) == len(slots)
            and all(re.fullmatch(r'M[A-Za-z0-9_]{1,7}\.OBJ', n) for n in slots), 'invalid DOS slots')
    expected = [n+'+' for n in slots[:-1]] + [
        slots[-1]+',', 'GAME.EXE,', 'GAME.MAP,', '+'.join(LIBRARIES)+',', OPTIONS]
    require(spec['libraries'] == LIBRARIES and response.splitlines() == expected, 'response drift')
    return slots


def resolve(spec, manifest, ledger):
    """No kit objects, hidden substitutions, discarded sibling publics or partial donors."""
    rows = manifest['game_objects'] + manifest['runtime_objects']
    hashes = {r['identity']['sha256'] for r in rows}
    by_name = {r['symbol']: r for r in manifest['game_objects']}
    by_runtime = {r['member_sha256']: r for r in manifest['runtime_objects']}
    require(len(by_name) == len(manifest['game_objects']) and set(by_name)==set(ledger['targets'])
            and len(by_runtime)==len(manifest['runtime_objects']), 'incomplete or duplicate input')
    publics = {}
    for symbol, row in by_name.items():
        publics.setdefault(row['identity']['sha256'], set()).add(symbol)
    used, objects, unbound = set(), {}, []
    for key, binding in spec['slots'].items():
        if binding is None:
            unbound.append(key)
            continue
        if 'variant' in binding:
            names=set(binding['publics'])
            require(binding['variant']=='src/whole/'+key[:-4]+'.c' and names and names<=by_name.keys(),
                    'unknown variant scope '+key)
            donors={by_name[n]['identity']['sha256'] for n in names}
            require(not used & donors and set.union(*(publics[h] for h in donors))==names,
                    'partial or duplicate variant '+key)
            used.update(donors)
            objects[key]=binding
            continue
        if set(binding)=={'runtime'}:
            runtime=binding['runtime']
            if key=='M91.OBJ':
                from zi_batch import PROFC_OLD,PROFC_NEW
                if runtime==PROFC_OLD and PROFC_NEW in by_runtime:
                    runtime=PROFC_NEW
            row = by_runtime.get(runtime)
            require(row and row['identity']['sha256']==runtime, 'unknown runtime member '+key)
        else:
            require(set(binding)=={'public','count'} and binding['public'] in by_name, 'unknown public '+key)
            row = by_name[binding['public']]
            require(len(publics[row['identity']['sha256']]) == binding['count'], 'changed object scope '+key)
        digest = row['identity']['sha256']
        require(digest not in used, 'duplicate input '+key)
        objects[key] = row
        used.add(digest)
    safeguards = [k for k in ('unit_transfers','message_suffix') if ledger.get(k)]
    grouped={p for r in objects.values() if 'variant' in r for p in r['publics']}
    scaffolds=sorted({t['source'] for n,t in ledger['targets'].items() if t.get('scaffold') and n not in grouped})
    outstanding = dict(unbound=unbound, unused=sorted(hashes-used), partial_ownership=safeguards,
                       scaffolds=scaffolds)
    return objects, outstanding


def checked_copy(path, dest, pin):
    require(path.is_file() and identity(path)==pin, 'input changed '+str(path))
    shutil.copyfile(path, dest)
    require(identity(dest)==pin, 'staged copy changed '+dest.name)


def construct(work, objects, spec):
    """Only recipe inputs and actual verified objects reach the DOS workspace."""
    tools = link_lane.toolchain_identity()
    lock = read_json(ROOT/'layout/toolchain.json')
    rsp = SOURCE/'GAME.RSP'
    require(order(spec, rsp.read_text(encoding='ascii')) == list(objects), 'unresolved input order')
    for key,row in objects.items():
        if 'constructed' in row:
            require(identity(work/key)==row['identity'],'changed source-built input')
            continue
        src = (ROOT / row['object']).resolve()
        require(src.is_relative_to((ROOT/'build/recovered').resolve()), 'object outside recovered tree')
        checked_copy(src, work/key, row['identity'])
    for name in ('GAME.RSP','GAME.DEF'):
        checked_copy(SOURCE/name, work/name, identity(SOURCE/name))
    for name,src in LIBRARIES.items():
        checked_copy(ROOT/src, work/name, lock['files'][src])
    checked_copy(ROOT/link_lane.WINSTUB, work/'WINSTUB.EXE', tools['winstub_pin'])
    env = {k:v for k,v in os.environ.items() if k.upper() in ('SYSTEMROOT','WINDIR','COMSPEC')}
    proc = subprocess.run([ROOT/lock['runner'], '-d', ROOT/link_lane.LINKER, '@GAME.RSP'],
                          cwd=work, env=env, stdin=subprocess.DEVNULL, capture_output=True, timeout=300)
    log = (proc.stdout+proc.stderr).decode('latin1')
    (ROOT/'build/whole').mkdir(exist_ok=True)
    (ROOT/'build/whole/link.log').write_text(log,encoding='latin1')
    # The pinned 16-bit runner reports its host mode before LINK starts.
    diagnostics=log.removeprefix('Warning: running program in real mode: DPMI, VCPI, or HIMEM host required')
    require('Segmented Executable Linker  Version 5.30' in diagnostics,'unexpected linker')
    require(not proc.returncode and (work/'GAME.EXE').is_file() and (work/'GAME.MAP').is_file()
            and not re.search(r'\b(?:warning|error|fatal(?!\.asm\))|L[1-9]\d{3})\b',diagnostics,re.I),
            'LINK failed or emitted diagnostics\n'+log[-1200:])
    link_lane.require_toolchain_identity(tools)
    return work/'GAME.EXE'


def compare(original, built):
    count = abs(len(original)-len(built)) + sum(a!=b for a,b in zip(original,built))
    result = dict(size=len(built), sha256=sha256(built), different_bytes=count)
    if not count:
        require(built == original, 'whole-file mismatch')
        ne.parse(built)
        rc31.prove(original,built,rc31.SCRIPT.read_bytes())
    return result


def residuals(original,built):
    """Report differences, never normalize them. Debt is keyed by file offset."""
    from collections import Counter
    labels={}
    old=ne.parse(original)
    new=ne.parse(built)
    def topology(n):
        def rel(r):
            return (r['source_type'],r['flags'],json.dumps(r['target'],sort_keys=True),sorted(r['sites']))
        return [(s['file_offset'],s['logical_size'],s['allocation_size'],s['flags'],
                 sorted(rel(r) for r in s['relocations'])) for s in n['segments']]
    for s in old['segments']:
        base=s['file_offset']
        for pos in range(s['logical_size']):
            labels[base+pos]=('ordinary',s['number'],pos)
        for r in s['relocations']:
            for site in r['sites'] if not r['additive'] else ():
                for i in range(2):
                    labels[base+site+i]=('chain',s['number'],site+i)
        if 'relocation_table_offset' in s:
            begin=s['relocation_table_offset']
            for i in range(2+8*len(s['relocations'])):
                labels[begin+i]=('table',s['number'],i)
    out=[]
    for p in range(max(len(original),len(built))):
        x,y=original[p:p+1],built[p:p+1]
        if x!=y:
            kind,sg,off=labels.get(p,('other',None,None))
            out.append(dict(file_offset=p,kind=kind,segment=sg,offset=off,
                            expected=x.hex(),actual=y.hex()))
    return dict(same_layout_and_relocations=topology(old)==topology(new),
                by_kind=dict(Counter(r['kind'] for r in out)),residuals=out)


def pack6(work,r,src):
    """Compile the catalogued Pack source with the original 6.00A tools."""
    lock=read_json(ROOT/'layout/toolchain.json')
    directory=work/'P6'
    directory.mkdir()
    for name,pin in r['msc6'].items():
        require(name.startswith('toolchain/msc600a/BIN/') and Path(name).name==name.split('/')[-1]
                and name in lock['files'] and lock['files'][name]==pin,'unlocked MSC 6 input')
        checked_copy(ROOT/name,directory/Path(name).name,pin)
    (directory/'INPUT.C').write_bytes(src)
    env=dict(SYSTEMROOT=os.environ['SYSTEMROOT'],PATH=str(directory),MSDOS_PATH=str(directory),
             TEMP='.',TMP='.',MSDOS_TEMP='.')
    args=[ROOT/lock['runner'],'CL.EXE','/c','/AL','/Gs','/NT','SIMTWO_MODULE','/Oegs','/Zi','INPUT.C']
    proc=subprocess.run(args,cwd=directory,env=env,stdin=subprocess.DEVNULL,
                        capture_output=True,timeout=60)
    require(not proc.returncode and b'6.00A' in proc.stderr,'MSC6 Pack failed')
    return (directory/'INPUT.OBJ').read_bytes()


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    group=parser.add_mutually_exclusive_group()
    group.add_argument('--inventory',action='store_true')
    group.add_argument('--smoke',action='store_true',help='exercise structural LINK and RC only')
    group.add_argument('--verify-only',action='store_true',help='prove a proposed full recipe without admission')
    group.add_argument('--admit',action='store_true',help='supervisor only, activate the complete proven recipe')
    args=parser.parse_args()
    import whole_build
    if args.inventory:
        spec=read_json(SPEC)
        slots=order(spec,(SOURCE/'GAME.RSP').read_text(encoding='ascii'))
        proof=whole_build.installed()
        print(json.dumps(dict(slots=len(slots),sources=list(read_json(whole_build.SPEC)),
                              admitted=bool(proof),open=proof['open'] if proof else None)))
    elif args.smoke:
        with tempfile.TemporaryDirectory(dir=ROOT/'build') as tmp:
            work=Path(tmp)
            link_lane.toolchain_identity()
            host,_=link_lane._run_link(work)
            receipt,bound=rc31.bind(host,rc31.SCRIPT,work,rc31.source(rc31.SCRIPT),rc31.toolchain())
            require(len(ne.parse(bound.read_bytes())['resources'])==41 and receipt['rc_output']['sha256']==
                    'f75fef8ba7b80c2393b3f1c72a9f03a6fbd8c3d78b3768369b68788c39872705','RC smoke failure')
            print('Structural trial only, 41 resources, no admission')
    else:
        whole_build.command(args)


if __name__ == '__main__':
    try:
        main()
    except (FormatError, OSError, subprocess.SubprocessError) as exc:
        raise SystemExit(str(exc))
