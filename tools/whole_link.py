"""Build from admitted objects in tracked order. This diagnostic never changes admission state."""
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
        if 'trial' in row or 'variant' in row:
            require(identity(work/key)==row['identity'],'changed diagnostic input')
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


def variants(work,objects,manifest,ledger):
    """Prove regrouped inputs against the union of complete admitted objects."""
    import compiler, image, intake_scratch, omf, recovery_gate, zi_batch
    env=zi_batch.environment()
    todo={k:v for k,v in objects.items() if 'variant' in v}
    if not todo:
        return {}
    jobs=[dict(source=r['variant'],flags=zi_batch.fresh_flags(r)) for r in todo.values()]
    results=compiler.compile_batch(jobs,timeout=240)
    audit={}
    try:
        for (name,r),(obj,receipt) in zip(todo.items(),results,strict=True):
            require(obj and not re.search(r'warning|error|ignor',receipt['stdout'],re.I),
                    'failed variant compile '+name)
            compiler.validate_receipt(receipt)
            require(identity(obj)['sha256']==r['sha256'],'changed variant '+name)
            m=omf.parse(obj.read_bytes())
            require('codeview' in m and sorted(p['name'] for p in m['publics'] if not p['local'])==r['publics'],
                    'variant public set drift '+name)
            targets={n:ledger['targets'][n] for n in r['publics']}
            if all(t.get('kind')=='DATA' for t in targets.values()):
                recovery_gate.check_data_member(m,*env,targets)
            else:
                if name=='M61.OBJ':
                    # The link-only group ALLOC maps all 33 MAPSYM anchors
                    # to physical GR. Preserve the prior physical addresses.
                    require(r['sha256']=='296eed5311bf625cd9605157d2b84f1a1fe646ef4a7e23e4eb0daf4b7e7d094e'
                            and r['segment']=='ALLOC' and len(targets)==33
                            and all(t['segment']==2 and t['code_segment']=='GR_MODULE'
                                    for t in targets.values()),'unreviewed allocator group')
                    targets={n:dict(t,code_segment='ALLOC') for n,t in targets.items()}
                recovery_gate.check_member(m,*env,targets)
            cmp,actual=image.regenerate(m,*env)
            require(not cmp.get('scaffold_segments') and not cmp.get('helper_stand_in_calls')
                    and cmp['fixups_equal']==cmp['fixups_total'] and not cmp['issues'],
                    'incomplete link variant '+name)
            prior={}
            for row in manifest['game_objects']:
                if row['symbol'] in targets:
                    prior[row['identity']['sha256']]=row
            old={}
            shared=set()
            for row in prior.values():
                _,placed=image.regenerate(omf.parse((ROOT/row['object']).read_bytes()),*env)
                duplicate=old.keys() & placed.keys()
                require(all(old[q]==placed[q] for q in duplicate) and not shared & duplicate,
                        'conflicting ownership '+name)
                shared.update(duplicate)
                old.update(placed)
            reviewed={'M10.OBJ':range(0xc0d4,0xc0da),'M237.OBJ':range(0xc686,0xc688)}
            require(shared=={(10,i) for i in reviewed.get(name,())},'unreviewed duplicate claims')
            require(actual==old,'variant changed a byte or loader role '+name)
            checked_copy(obj,work/name,receipt['object_identity'])
            objects[name]=dict(variant=r['variant'],identity=identity(work/name))
            audit[name]=dict(source=receipt['source_identity'],flags=receipt['flags'],members=sorted(prior),
                             object=identity(work/name),placement=zi_batch.digest(sorted(actual.items())),
                             shared=sorted(shared),initialized=len(actual),result=cmp['result'],fixups=cmp['fixups_total'])
    finally:
        for directory in {r['batch_directory'] for _,r in results}:
            intake_scratch.remove(ROOT/directory)
    return audit


def transferred(manifest,ledger):
    """Omit only fully relinquished donors, after replaying both sides."""
    import image, omf, zi_batch
    records=ledger.get('unit_transfers',[])
    if not records:
        return {}
    result=image.build(write=False)
    require(result['status']=='HYBRID_EXACT' and not result['claim_conflicts']['bytes'],'invalid transfers')
    env=zi_batch.environment()
    by_id={r['identity']['sha256']:r for r in manifest['game_objects']}
    donors={}
    for h in sorted({r['donor'] for r in records}):
        rows=[r for r in records if r['donor']==h]
        _,placed=image.regenerate(omf.parse((ROOT/by_id[h]['object']).read_bytes()),*env)
        used={(s,i) for r in rows for s,a,b in r['initialized'] for i in range(a,b)}
        if used==set(placed) and used and not any(r['retained_prefix'] for r in rows):
            donors[h]=rows[0]['source']
    return donors


def pack6(work,r,src):
    """Trial only. No credit for replacing the admitted assembly recipe."""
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
    require(not proc.returncode and b'6.00A' in proc.stderr,'MSC6 Pack trial failed')
    return (directory/'INPUT.OBJ').read_bytes()


def diagnostic(work,objects,trial):
    """Unadmitted layout experiments must be explicit, source-built and hash-pinned."""
    import c2_emu, compiler_profiles
    for name,r in trial.items():
        path=(ROOT/r['source']).resolve()
        require(path.is_relative_to(ROOT) and path.suffix=='.c','unsafe trial input')
        src=path.read_bytes()
        require(sha256(src)==r['source_hash'], 'trial source drift '+name)
        if 'msc6' in r:
            require(name=='M243.OBJ','unexpected MSC6 substitution')
            obj=pack6(work,r,src)
        else:
            flags=compiler_profiles.profile_flags('unit-zi',r['segment'])
            build=c2_emu.compile_c(src,flags,stem=r['stem'])
            require(build.obj and not any(build.rc.values()),'trial compiler failed '+name)
            obj=build.obj
        require(sha256(obj)==r['sha256'],'trial object drift '+name)
        (work/name).write_bytes(obj)
        objects[name]=dict(trial=r,identity=identity(work/name))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    group = parser.add_mutually_exclusive_group()
    group.add_argument('--inventory', action='store_true')
    group.add_argument('--smoke', action='store_true', help='exercise fresh structural LINK and RC only')
    group.add_argument('--trial',type=Path,help='explicit diagnostic substitutions only, never exact credit')
    args = parser.parse_args()
    spec = read_json(SPEC)
    order(spec, (SOURCE/'GAME.RSP').read_text(encoding='ascii'))
    manifest = read_json(ROOT/'build/recovered/manifest.json')
    ledger = read_json(ROOT/'src/recovery.json')
    selected, issues = resolve(spec, manifest, ledger)
    omitted={} if args.smoke else transferred(manifest,ledger)
    require(set(omitted)<=set(issues['unused']),'fully relinquished donor still selected')
    issues['unused']=sorted(set(issues['unused'])-set(omitted))
    if args.inventory:
        print(json.dumps(dict(resolved=len(selected),variants=[n for n,r in selected.items() if 'variant' in r],
                              omitted=omitted,blockers=issues),indent=2))
        return
    if not args.smoke:
        if args.trial is None:
            require(not any(issues.values()), 'not link-ready, inspect --inventory')
        from verify_recovery import verify
        verify(manifest, ledger['targets'], publish=False)
    with tempfile.TemporaryDirectory(dir=ROOT/'build') as tmp:
        work = Path(tmp)
        if args.smoke:
            link_lane.toolchain_identity()
            host, _ = link_lane._run_link(work)
        else:
            audit=variants(work,selected,manifest,ledger)
            if args.trial is not None:
                trial=read_json(args.trial)
                require(not set(trial).intersection(audit) and set(trial)<=set(spec['slots']) and set(issues['unbound'])<=set(trial),
                        'incomplete diagnostic inputs')
                diagnostic(work,selected,trial)
                selected={k:selected[k] for k in spec['slots']}
            host = construct(work,selected,spec)
        receipt, bound = rc31.bind(host,rc31.SCRIPT,work,rc31.source(rc31.SCRIPT),rc31.toolchain())
        result = bound.read_bytes()
        if args.smoke:
            require(len(ne.parse(result)['resources'])==41 and receipt['rc_output']['sha256'] ==
                    'f75fef8ba7b80c2393b3f1c72a9f03a6fbd8c3d78b3768369b68788c39872705', 'RC smoke failure')
            print('Structural trial only, 41 resources, no admission')
            return
        verdict = compare(fixture('SIMANTW.EXE'), result)
        report=dict(verdict,**residuals(fixture('SIMANTW.EXE'),result),
                    diagnostic_only=args.trial is not None, whole_executable_build=False,
                    inputs={k:v['identity'] for k,v in selected.items()},
                    substitutions=trial if args.trial is not None else {},variants=audit,omitted=omitted,binding=receipt)
        write_json(ROOT/'build/whole/residuals.json',report)
        print(json.dumps(dict(verdict,by_kind=report['by_kind'],diagnostic_only=report['diagnostic_only'],
                              same_layout_and_relocations=report['same_layout_and_relocations'],
                              report='build/whole/residuals.json')))
        if args.trial is not None:
            raise SystemExit('diagnostic inputs, no whole-file credit')
        require(not verdict['different_bytes'], 'bound file is not exact')
        out = ROOT/'build/whole'
        out.mkdir(exist_ok=True)
        checked_copy(bound, out/'SIMANTW.EXE', receipt['output'])
        write_json(out/'diagnostic.json',dict(comparison=verdict, binding=receipt, inputs={
            name:row['identity'] for name,row in selected.items()}))


if __name__ == '__main__':
    try:
        main()
    except (FormatError, OSError, subprocess.SubprocessError) as exc:
        raise SystemExit(str(exc))
