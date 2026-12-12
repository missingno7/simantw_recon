"""Reprove whole or fragment C admissions together with a single validation gate."""
import argparse
import copy
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import time
from common import ROOT, FormatError, identity, read_json, write_json, sha256, fixture, relative
import compiler
import compiler_profiles as profiles
import omf

CACHE = ROOT/'build/zi-batch'
EVIDENCE = 'evidence/experiments/zi'
CAT = 'layout/compiler-profiles.json'
REC = 'src/recovery.json'
MAN = 'build/recovered/manifest.json'


def need(condition, reason):
    if not condition:
        raise FormatError(reason)


def fresh_flags(row):
    return profiles.profile_flags('unit-zi', row['segment'])


def cache_file(row):
    return CACHE / (row['zi_object']+'.json')


def cached(row, locks):
    receipt = read_json(cache_file(row))
    need(receipt['source']==row['source'] and receipt['flags']==fresh_flags(row)
         and receipt['compiler']=='msc700' and receipt['source_identity']['sha256']==row['source_sha256']
         and receipt['object_identity']['sha256']==row['zi_object']
         and receipt['toolchain_lock_sha256']==identity(ROOT/'layout/toolchain.json')['sha256']
         and receipt['object']=='build/zi-batch/'+row['zi_object']+'.obj', 'checkpoint mismatch')
    compiler.validate_receipt(receipt, locks)
    return receipt


def prepare(rows):
    CACHE.mkdir(exist_ok=True, parents=True)
    pending = []
    locks = set()
    for r in rows:
        if cache_file(r).exists():
            cached(r, locks)
        else:
            pending.append(r)
    for start in range(0,len(pending),24):
        group = pending[start:start+24]
        jobs = [dict(source=r['source'],flags=fresh_flags(r)) for r in group]
        results = compiler.compile_batch(jobs, timeout=360)
        for r,(obj,receipt) in zip(group,results,strict=True):
            if not obj or identity(obj)['sha256']!=r['zi_object']:
                print('FAILED',r['source'],receipt.get('object_identity'),receipt['stdout'][-200:],flush=True)
                continue
            dst = cache_file(r).with_suffix('.obj')
            shutil.copyfile(obj,dst)
            receipt['object']=relative(dst)
            compiler.validate_receipt(receipt,locks)
            tmp=dst.with_suffix('.tmp')
            write_json(tmp, receipt)
            os.replace(tmp,cache_file(r))
        import intake_scratch
        for name in {rec['batch_directory'] for _,rec in results}:
            intake_scratch.remove(ROOT/name)
        print('Compiled',start+len(group),'of',len(pending),flush=True)



def load_view(m):
    """Compare entire loadable OMF. Only debug indices and emission order disappear."""
    debug = {s['index'] for s in m.get('debug_sections', [])}
    secs = [s for s in m['segments'] if s['index'] not in debug]
    indices = {s['index']:i for i,s in enumerate(secs,1)}
    indices[0]=0

    def norm(row):
        return {k:(indices[v] if k=='segment' else v) for k,v in row.items() if k!='type_index'}

    def ref(f,k):
        method, index = f[k+'_method'], f[k+'_index']
        if method==0:
            return indices[index]
        if method==2:
            return norm(m['externals'][index-1])
        return index

    def name(s):
        if s['class']=='FAR_DATA' and s['name']=='INPUT%d_DATA'%s['index']:
            return 'INPUT#_DATA'
        return s['name']

    def order(items):
        return sorted(items,key=lambda x:json.dumps(x,sort_keys=True))

    def fix(f):
        return [indices[f['segment']], f['offset'], f['location_type'], f['width'],
                f['self_relative'], f['frame_method'], ref(f,'frame'),
                f['target_method'], ref(f,'target'), f['displacement']]

    return dict(segments=[dict(s,index=indices[s['index']],name=name(s)) for s in secs],
                groups=[dict(g,segments=[indices[i] for i in g['segments']]) for g in m['groups']],
                publics=order([norm(p) for p in m['publics']]),
                commons=[norm(p) for p in m['commons']], aliases=m['aliases'],
                backpatches=[norm(p) for p in m['backpatches']], fixups=order(map(fix,m['fixups'])),
                end=m.get('modend_hex'))


def digest(obj):
    return sha256(json.dumps(obj,sort_keys=True,separators=(',',':')).encode())


def check_pair(old,new,targets,env):
    import image, recovery_gate
    need('codeview' not in old and 'codeview' in new,'expected one new CodeView stream')
    a,b=load_view(old),load_view(new)
    need(a==b,'load-object drift: '+str([k for k in a if a[k]!=b[k]]))
    ca,left=image.regenerate(old,*env)
    cb,right=image.regenerate(new,*env)
    need(left==right and left,'changed initialized bytes or loader roles')
    for m in (old,new):
        if any(t.get('kind')=='DATA' for t in targets.values()):
            recovery_gate.check_data_member(m,*env,targets)
        else:
            recovery_gate.check_member(m,*env,targets,scaffold=any(t.get('scaffold') for t in targets.values()))
    fields=('result','issues','literal_equal','literal_compared','fixups_equal','fixups_total','contributions')
    def describe(m,c):
        return dict(object=m['sha256'],**{k:c[k] for k in fields})
    need(all(ca[k]==cb[k] for k in fields[:-1]),'different strict comparison counts')
    return dict(before=describe(old,ca),after=describe(new,cb),load_sha256=digest(a),
                initialized=len(left),placement_sha256=digest(sorted(left.items())),
                debug=new['codeview'])


def environment():
    import ne,mapsym,library_match
    raw=fixture('SIMANTW.EXE')
    return raw,ne.parse(raw),mapsym.parse(fixture('SIMANTW.SYM')),library_match.import_symbols(
        ROOT/'toolchain/sdk300/WLIB/LIBW.LIB')


def prove(r,ledger,manifest,env,locks):
    src=r['source']
    receipt=cached(r,locks)
    prior_profile=('medium' if '/AM' in r['flags'] else profiles.identify_profile(r['flags'])[0])
    need(prior_profile==r['profile'],'prior profile label differs from receipt')
    targets={n:t for n,t in ledger['targets'].items() if t['source']==src}
    old=r['landed_object']
    rows=[z for z in manifest['game_objects'] if z['identity']['sha256']==old]
    need(targets and {z['symbol'] for z in rows}==set(targets) and len(rows)==len(targets),
         'not replacing a complete object')
    for z in rows:
        rec=z['receipt']
        compiler.validate_receipt(rec,locks)
        need(z['identity']==identity(ROOT/z['object'])==rec['object_identity']
             and rec['source']==src and rec['flags']==r['flags']==targets[z['symbol']]['flags']
             and rec['source_identity']==receipt['source_identity'], 'stale original '+src)
    import unit_check
    logs={}
    if 'warning' in receipt['stdout'].lower():
        need(sha256(unit_check.emulate((ROOT/src).read_bytes(),receipt['flags'],logs))==r['zi_object'],
             'diagnostic replay changed the object')
    restarts=unit_check.checked_restarts(receipt['stdout'],logs.get('c2_emu',''))
    prior=omf.parse((ROOT/rows[0]['object']).read_bytes())
    trial=omf.parse((ROOT/receipt['object']).read_bytes())
    evidence=check_pair(prior,trial,targets,env)
    evidence.update(source=src,restarts=restarts,diagnostic_replay=logs,source_identity=receipt['source_identity'],previous_profile=r['profile'],
                    previous_flags=r['flags'],previous_receipt=rows[0]['receipt'],receipt=receipt,
                    previous_targets=targets,profile='unit-zi',control='neutral',
                    previous_transfers=[t for t in ledger.get('unit_transfers',[]) if old in
                                        (t['donor'],t['receiver'])])
    return evidence



def validate_assignments(cat,recipes):
    active=cat.get('active_zi',{})
    need(set(active)=={n for n,t in recipes.items() if t.get('zi_trial')}, 'incomplete active /Zi assignments')
    checked={}
    for symbol,path in active.items():
        t=recipes[symbol]
        need(t['profile']=='unit-zi' and t['zi_trial']==t['profile_evidence']==path
             and path==EVIDENCE+'/'+t['zi_object']+'.json', 'inconsistent /Zi assignment')
        if path not in checked:
            need(identity(ROOT/path)==t['zi_identity'], 'altered /Zi proof')
            checked[path]=read_json(ROOT/path)
        p=checked[path]
        need(t['zi_identity']==recipes[next(iter(p['previous_targets']))]['zi_identity']
             and p['source']==t['source'] and p['profile']=='unit-zi'
             and t['flags']==p['receipt']['flags']
             and t['zi_object']==p['after']['object']==p['receipt']['object_identity']['sha256']
             and p['before']['object']==p['previous_receipt']['object_identity']['sha256']
             and p['previous_flags']==p['previous_targets'][symbol]['flags']
             and p['source_identity']==p['previous_receipt']['source_identity']==p['receipt']['source_identity']
             and p['control']=='neutral' and p['load_sha256'] and p['placement_sha256']
             and all(p[k]['result'] in profiles.GOOD and not p[k]['issues']
                     and p[k]['literal_equal']==p[k]['literal_compared']
                     and (p[k]['fixups_equal']==p[k]['fixups_total']
                          or (t.get('scaffold') and p['before']['fixups_equal']==p['after']['fixups_equal']
                              and p['before']['fixups_total']==p['after']['fixups_total'])) for k in ('before','after')),
             'inconsistent /Zi trial '+symbol)
    for path,p in checked.items():
        need(set(p['previous_targets'])=={n for n,v in active.items() if v==path}
             and identity(ROOT/p['source'])==p['source_identity'],'incomplete or stale /Zi source')


def replace(rows,ledger,manifest,cat,proofs):
    ledger,manifest,cat=copy.deepcopy((ledger,manifest,cat))
    mapping={}
    files=[]
    for r in rows:
        old,h=r['landed_object'],r['zi_object']
        trial=copy.deepcopy(proofs[h])
        member='build/recovered/zi-'+h+'.obj'
        path=EVIDENCE+'/'+h+'.json'
        receipt=trial['receipt']
        shutil.copyfile(ROOT/receipt['object'],ROOT/member)
        receipt['object']=member
        write_json(ROOT/path,trial)
        pin=identity(ROOT/path)
        files.extend([member,path])
        mapping[old]=h
        for n in trial['previous_targets']:
            t=ledger['targets'][n]
            t.update(profile='unit-zi',compiler='msc700',flags=receipt['flags'],zi_trial=path,
                     profile_evidence=path,zi_identity=pin,zi_object=h)
            cat.setdefault('active_zi',{})[n]=path
        for z in manifest['game_objects']:
            if z['symbol'] in trial['previous_targets']:
                z.update(object=member,identity=receipt['object_identity'],receipt=receipt)
    for record in ledger.get('unit_transfers',[]):
        for k in ('donor','receiver'):
            record[k]=mapping.get(record[k],record[k])
    for name,value in [(CAT,cat),(REC,ledger),(MAN,manifest)]:
        write_json(ROOT/name,value)
    return files


def coverage(report):
    need(report['status']=='HYBRID_EXACT' and not report['claim_conflicts']['bytes'],
         'image gate: '+str(report.get('problems',[])[:3]))
    gaps=report['intervals']
    if isinstance(gaps,dict):
        gaps=[i for v in gaps.values() for i in v]
    return (report['owned'],report['debt'],report['image_sha256'],
            sorted((r['start'],r['end'],r['lane']) for r in gaps))


def validate(before):
    subprocess.run([sys.executable,'-B','tools/validate.py'],cwd=ROOT,
                   check=True,stdin=subprocess.DEVNULL)
    report=read_json(ROOT/'build/validation/report.json')
    need(report['passed'] and coverage(read_json(ROOT/'build/image/ledger.json'))==before,
         'validation or ownership drift')
    return report['tests']['count']


def stage(rows,diagnose=True,switch=False):
    import image
    from verify_recovery import verify
    start=time.monotonic()
    ledger,manifest,cat=map(lambda s:read_json(ROOT/s),(REC,MAN,CAT))
    verify(manifest,ledger['targets'],publish=False)
    before=coverage(image.build(debt=True,write=False))
    print('Baseline',time.monotonic()-start,flush=True)
    env,locks=environment(),set()
    proofs={}
    rejects={}
    for r in rows:
        try:
            proofs[r['zi_object']]=prove(r,ledger,manifest,env,locks)
        except (ValueError,OSError,KeyError,IndexError) as exc:
            if not diagnose:
                raise
            rejects[r['source']]=str(exc)
    good=[r for r in rows if r['source'] not in rejects]
    need(good,'no verified sources: '+str(rejects))
    print('Strict pairs',len(good),time.monotonic()-start,flush=True)
    runtime_files=profiler(manifest) if switch else []
    def attempt(items):
        files=runtime_files+replace(items,ledger,manifest,cat,proofs)
        tests=validate(before)
        return dict(files=files,tests=tests)
    if diagnose:
        result=bisect(good,attempt,rejects)
    else:
        result=attempt(good)
    result.update(rejected=rejects,seconds=time.monotonic()-start,coverage=digest(before))
    write_json(CACHE/'stage.json',result)
    print('Validated staged batch',result['seconds'],flush=True)
    return result


RUNTIME='layout/runtime-ownership.json'
PROFC='toolchain/sdk310/WLIB/LIBW.LIB'
PROFC_PIN='234101bae0f50884a6e2f5f932ac2a53dd79c017ce174772b449a9d98e049c06'
PROFC_OLD='ab8009e1bb5ce50a0155275ac652c28a8150ca2000f0d02cba9e87f95d5b66db'
PROFC_NEW='c35ebe81b6e68d33dcf10cfc9847ae2a5480001420470495a6abab4162875add'


def profiler(manifest):
    """Use the uppercase public spelling needed by case-sensitive /NOI and M69."""
    import image, sdk_runtime
    ledger=read_json(ROOT/RUNTIME)
    record,=[r for r in ledger['members'] if r['member']=='profc.asm']
    row,=[r for r in manifest['runtime_objects'] if r['member']=='profc.asm']
    need(record['member_sha256']==row['member_sha256']==PROFC_OLD,'different original profiler')
    lib=ROOT/PROFC
    need(identity(lib)['sha256']==PROFC_PIN,'changed SDK310 library')
    new,=[m for m in omf.library_modules(lib.read_bytes()) if sha256(m)==PROFC_NEW]
    a=sdk_runtime.parse((ROOT/row['object']).read_bytes())
    b=sdk_runtime.parse(new)
    env=environment()
    oldcmp,old=image.regenerate(a,*env)
    newcmp,actual=image.regenerate(b,*env)
    need(old==actual and len(old)==74 and newcmp['result']=='CONFIRMED_MEMBER'
         and [dict(p,name=p['name'].upper()) for p in a['publics']]==b['publics'],
         'profiler contribution or exports changed')
    evidence=EVIDENCE+'/profc.json'
    obj=row['object']
    need(obj.startswith('build/recovered/') and Path(obj).name==obj[16:], 'unexpected runtime path')
    write_json(ROOT/evidence,dict(previous=record,previous_comparison=oldcmp,comparison=newcmp,
        library=PROFC,identity=identity(lib),new_object=PROFC_NEW,
        reason='M69 PASCAL references PROFSTART/PROFSTOP under case-sensitive LINK /NOI'))
    (ROOT/obj).write_bytes(new)
    record.update(library=PROFC,library_identity=identity(lib),member_sha256=PROFC_NEW,
                  publics=[p['name'] for p in b['publics']],evidence=evidence,
                  scope='REUSE_HISTORICAL_OBJECT; SDK 3.10 profc, uppercase PASCAL spellings')
    row.update(library=PROFC,object=obj,identity=identity(ROOT/obj),member_sha256=PROFC_NEW)
    write_json(ROOT/RUNTIME,ledger)
    return [RUNTIME,evidence,obj]

def bisect(rows, attempt, rejects):
    """Retry cumulative prefixes, so a cross-unit conflict only excludes its last participant."""
    accepted=[]
    def visit(chunk):
        try:
            result=attempt(accepted+chunk)
        except (ValueError,subprocess.CalledProcessError) as exc:
            if len(chunk)==1:
                rejects[chunk[0]['source']]=str(exc)
                return None
            if len(chunk)==len(rows):
                attempt([])  # systemic failure must stop immediately
            mid=len(chunk)//2
            visit(chunk[:mid])
            return visit(chunk[mid:])
        accepted.extend(chunk)
        return result
    result=visit(rows)
    need(accepted,'no valid subset')
    return result or attempt(accepted)


def plan(rows):
    import re
    ledger=read_json(ROOT/REC)
    used=set()
    todo=[]
    for r in rows:
        src=r['source']
        need(src not in used and (ROOT/src).resolve().is_relative_to((ROOT/'src').resolve())
             and src.endswith('.c') and re.fullmatch(r'\w+',r['segment'],re.ASCII)
             and all(re.fullmatch('[a-f0-9]{64}',r[k]) for k in ('zi_object','landed_object','source_sha256'))
             and r['zi_object'] not in used and r['landed_object'] not in used
             and identity(ROOT/src)['sha256']==r['source_sha256'],'duplicate, stale or unsafe row '+src)
        used.update((src,r['zi_object'],r['landed_object']))
        targets=[t for t in ledger['targets'].values() if t['source']==src]
        need(targets,'no active targets '+src)
        if all(t.get('zi_object')==r['zi_object'] for t in targets):
            continue
        need(all(t['flags']==r['flags'] and '/NT'+r['segment'] in t['flags']
                 and not t.get('zi_trial') for t in targets), 'changed source scope '+src)
        need(not (ROOT/EVIDENCE/(r['zi_object']+'.json')).exists() and
             not (ROOT/'build/recovered'/('zi-'+r['zi_object']+'.obj')).exists(), 'would overwrite a trial')
        todo.append(r)
    return todo


def transact(folder,result):
    import publication, validate
    # Backup the exact core and all tracked side files together. The normal
    # publication lock remains held through the last live acceptance gate.
    names=publication.CORE+[CAT,'docs/image.json','build/image/ledger.json',
                            'build/image/SIMANTW.EXE']+result['files']
    need(len(set(names))==len(names),'duplicate transaction destination')
    entries=[]
    backup=CACHE/'backup'
    backup.mkdir(exist_ok=True)
    for i,name in enumerate(names):
        dst=ROOT/name
        src=folder/name
        need(dst.resolve()==dst and dst.is_relative_to(ROOT) and src.is_file()
             and src.resolve()==src and src.is_relative_to(folder),'unsafe destination')
        old=identity(dst) if dst.is_file() else None
        if old is not None:
            publication.atomic_bytes(backup/str(i),dst.read_bytes())
            need(identity(backup/str(i))==old,'backup failed')
        entries.append(dict(path=name,old=old,new=identity(src)))
    journal=CACHE/'transaction.json'
    publication.atomic_json(journal,dict(status='PREPARED',entries=entries))
    try:
        for e in entries:
            publication.atomic_bytes(ROOT/e['path'],(folder/e['path']).read_bytes())
            need(identity(ROOT/e['path'])==e['new'],'installation drift')
        validate.main(locked=True)
        need(digest(coverage(read_json(ROOT/'build/image/ledger.json')))==result['coverage'],
             'live coverage differs from stage')
        publication.atomic_json(journal,dict(status='COMMITTED',entries=entries))
    except BaseException:
        rollback()
        raise
    for i,e in enumerate(entries):
        (backup/str(i)).unlink(missing_ok=True)


def rollback():
    import publication
    journal=CACHE/'transaction.json'
    if not journal.exists():
        return
    record=read_json(journal)
    if record['status']!='PREPARED':
        return
    for i,e in enumerate(record['entries']):
        path=ROOT/e['path']
        need(path.resolve()==path and path.is_relative_to(ROOT) and
             (e['path'] in publication.CORE+[RUNTIME,CAT,'docs/image.json','build/image/ledger.json',
                                           'build/image/SIMANTW.EXE'] or
              path.parent in (ROOT/EVIDENCE, ROOT/'build/recovered')), 'unsafe recovery path')
        need((identity(path) if path.exists() else None) in (e['old'],e['new']),
             'manual change since interrupted batch: '+str(path))
        if e['old']:
            need(identity(CACHE/'backup'/str(i))==e['old'],'missing original backup')
    for i,e in enumerate(record['entries']):
        path=ROOT/e['path']
        if e['old']:
            publication.atomic_bytes(path,(CACHE/'backup'/str(i)).read_bytes())
        else:
            path.unlink(missing_ok=True)
    publication.atomic_json(journal,dict(status='ROLLED_BACK'))


def run(args):
    import publication, integrate, intake_scratch
    start=time.monotonic()
    with publication.file_lock(ROOT/'build/zi-batch.lock',0,'another batch is active'):
        with publication.publication_lock():
            if args.publish:
                need(os.environ.get('SIMANTW_WORKER')=='supervisor','supervisor required')
                rollback()
                publication.recover()
            else:
                for journal in (publication.JOURNAL,CACHE/'transaction.json'):
                    need(not journal.exists() or read_json(journal)['status']!='PREPARED',
                         'pending publication, recover it first')
            original=integrate.baseline()
            runtime=identity(ROOT/RUNTIME)
            rows=plan(read_json(args.queue))
            if not rows:
                profiles.validate()
                print('All sources already migrated')
                return
            switch=args.profiler and any(r['member_sha256']==PROFC_OLD
                                        for r in read_json(ROOT/RUNTIME)['members'])
        prepare(rows)
        compile_seconds=time.monotonic()-start
        with intake_scratch.stage_directory() as temp:
            folder=Path(temp)
            integrate.snapshot(folder,True)
            if switch:
                (folder/PROFC).parent.mkdir(parents=True,exist_ok=True)
                shutil.copyfile(ROOT/PROFC,folder/PROFC)
            for r in rows:
                for f in (cache_file(r),cache_file(r).with_suffix('.obj')):
                    if f.exists():
                        dst=folder/f.relative_to(ROOT)
                        dst.parent.mkdir(parents=True,exist_ok=True)
                        shutil.copyfile(f,dst)
            write_json(folder/'build/requests.json',rows)
            env=dict(os.environ,SIMANT_COMPILER_REFERENCE='1',PYTHONDONTWRITEBYTECODE='1',
                     TEMP=temp,TMP=temp,TMPDIR=temp)
            cmd="import sys;sys.path.insert(0,'tools');import zi_batch as z;z.stage(z.read_json(z.ROOT/'build/requests.json'),switch="+repr(switch)+")"
            subprocess.run([sys.executable,'-B','-c',cmd],cwd=folder,env=env,check=True,stdin=subprocess.DEVNULL)
            result=read_json(folder/'build/zi-batch/stage.json')
            with publication.publication_lock():
                need(original==integrate.baseline() and runtime==identity(ROOT/RUNTIME),'baseline changed')
                need(plan(rows)==rows,'source changed')
                if args.publish:
                    transact(folder,result)
        result.update(published=args.publish,compiled_seconds=compile_seconds,total_seconds=time.monotonic()-start,
                      accepted=len(rows)-len(result['rejected']))
        write_json(CACHE/'last.json',result)
        print(json.dumps({k:v for k,v in result.items() if k!='files'},indent=2))
        if result['rejected']:
            raise SystemExit('Rejected entries retained their prior records. Fix them and resume the queue.')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__,allow_abbrev=False)
    parser.add_argument('queue',type=Path)
    parser.add_argument('--profiler',action='store_true',help='also prove SDK 3.10 uppercase PROFSTART/PROFSTOP')
    parser.add_argument('--publish',action='store_true')
    try:
        run(parser.parse_args())
    except (OSError,ValueError,subprocess.CalledProcessError) as exc:
        raise SystemExit('Batch stopped: '+str(exc))
