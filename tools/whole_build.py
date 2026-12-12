"""Source-only reconstruction of the complete LINK input set."""
from pathlib import Path
import tempfile
import json
import re
from common import ROOT,read_json,write_json,identity,fixture,sha256,relative
import whole_link as link
from whole_link import require
import compiler_profiles,compiler,assembler,omf

SPEC=ROOT/'layout/whole-sources.json'
OUT=ROOT/'build/whole'
ADMISSION=ROOT/'evidence/recovery/whole/build.json'


def construct_sources(inputs,work):
    import intake_scratch
    compiled={}
    jobs=[]
    for name,r in inputs.items():
        src=ROOT/r['source']
        require(src.parent==link.SOURCE and src.resolve()==src and
                re.fullmatch(r'M\w{1,7}\.OBJ',name), 'bad whole input')
        if r['profile']=='pack6-zi':
            require(name=='M243.OBJ','unexpected MSC6 input')
            flags=compiler_profiles.catalog()['other_compilers']['pack6-zi']['flags']
            data=link.pack6(work,read_json(ROOT/'layout/pack6.json'),src.read_bytes())
            (work/name).write_bytes(data)
        elif r['profile']=='masm600':
            require(name=='M247.OBJ','unexpected glyph input')
            obj,rec=assembler.assemble_source(r['source'],'masm600')
            assembler.validate_receipt(rec)
            flags=rec['flags']
            link.checked_copy(obj,work/name,rec['object_identity'])
        else:
            require(r['profile']=='unit-zi','unknown source profile')
            flags=compiler_profiles.profile_flags('unit-zi',r['segment'])
            jobs.append((name,dict(source=r['source'],flags=flags,dos_stem=r['stem'])))
        compiled[name]=dict(source=r['source'],input=identity(src),flags=flags,profile=r['profile'])
    for start in range(0,len(jobs),20):
        part=jobs[start:start+20]
        results=compiler.compile_batch([j for _,j in part],timeout=300)
        try:
            for (name,job),(obj,rec) in zip(part,results,strict=True):
                require(obj and rec['source_identity']==compiled[name]['input'] and
                        rec['flags']==job['flags'], 'compiler failure '+name+' '+rec['stdout'][-400:])
                compiler.validate_receipt(rec)
                link.checked_copy(obj,work/name,rec['object_identity'])
                compiled[name]['log']=rec['stdout']
                if identity(work/name)['sha256']!=inputs[name]['sha256']:
                    print('DRIFT',name,identity(work/name),flush=True)
        finally:
            for folder in {r['batch_directory'] for _,r in results}:
                intake_scratch.remove(ROOT/folder)
        print('Built',start+len(part),'of',len(jobs),'MSC7 inputs',flush=True)
    for name,r in inputs.items():
        require(identity(work/name)['sha256']==r['sha256'],'different object '+name)
    return compiled



def select(work,manifest,inputs):
    spec=read_json(link.SPEC)
    slots=link.order(spec,(link.SOURCE/'GAME.RSP').read_text(encoding='ascii'))
    require(set(inputs)=={k for k in slots if 'source' in spec['slots'][k]},'incomplete replacements')
    owned={r['identity']['sha256']:r for r in manifest['game_objects']+manifest['runtime_objects']}
    objects={}
    for key in slots:
        r=spec['slots'][key]
        if key in inputs:
            require(r==dict(source=inputs[key]['source']) and identity(work/key)['sha256']==inputs[key]['sha256'],
                    'recipe drift '+key)
            objects[key]=dict(constructed=r['source'],identity=identity(work/key))
        else:
            require(set(r)=={'admitted'} and r['admitted'] in owned,'unadmitted member '+key)
            objects[key]=owned[r['admitted']]
    require(len({o['identity']['sha256'] for o in objects.values()})==len(objects),'repeated whole input')
    return spec,objects


def build_bound(work,manifest,inputs):
    spec,objects=select(work,manifest,inputs)
    host=link.construct(work,objects,spec)
    rc=link.rc31
    receipt,bound=rc.bind(host,rc.SCRIPT,work,rc.source(rc.SCRIPT),rc.toolchain())
    built=bound.read_bytes()
    original=fixture('SIMANTW.EXE')
    delta=dict(link.compare(original,built),**link.residuals(original,built))
    write_json(OUT/'residuals.json',dict(delta,whole_executable_build=False,
        inputs={k:v['identity'] for k,v in objects.items()},binding=receipt))
    print('Bound',delta['sha256'],delta['different_bytes'],delta['by_kind'],flush=True)
    return objects,built,delta


FAR={'M39.OBJ':('GDI7_DATA',9,0x7220,10),'M67.OBJ':('FONT7_DATA',8,0x8e60,1328),
     'M40.OBJ':('BAR5_DATA',9,0x728a,0),'Mbar.OBJ':('BAR7_DATA',9,0x7260,42)}
BAR={'_mainMenu':(9,0x7260),'_menus':(9,0x7262),'_popups':(9,0x7276)}
TABLES={'M200.OBJ','M250.OBJ'}


def map_evidence(slot,m,names):
    require(slot in TABLES.union(FAR) and m['sha256']==read_json(SPEC)[slot]['sha256'],
            'unexpected whole placement request')
    if slot in TABLES:
        return {}
    name,seg,off,length=FAR[slot]
    rows=[s for s in m['segments'] if s['name']==name and s['class']=='FAR_DATA' and s['length']==length]
    require(len(rows)==1,'changed far declaration')
    idx=rows[0]['index']
    require(not any(z['segment']==idx for z in m['publics']) or slot=='Mbar.OBJ','unexpected far public')
    if slot in ('Mbar.OBJ','M40.OBJ'):
        for label,address in BAR.items():
            require(not names[label],'BAR anchor conflict')
            names[label].add(address)
    return {idx:(seg,off)}


SAVE={'OPENDLG','_ChangeDirectory','_LoadGame','_UpdateListBox','_FileSelect','SAVEASDLG'}
NATURAL='0d0f7b7c5c93ec91a7d3ae772ad953a17281d27180b2e6f3ad1be6fb30253b7e'
DIFF=[0xa2b7,*range(0xa2bb,0xa2c6)]
BSS={'Mb5.OBJ':(0xcab0,4),'Mb73.OBJ':(0xcabc,14),'Mb74.OBJ':(0xcb66,6),
     'Mb224.OBJ':(0xcbf4,12)}
RESTARTS={'M227.OBJ':['GetMyDis'],'M39.OBJ':['CopyBitmap2','CopyMonoBitmap']}


def exact_except_save(delta):
    require(delta['same_layout_and_relocations'] and delta['different_bytes']==12
            and delta['by_kind']=={'ordinary':12}
            and [(r['segment'],r['offset']) for r in delta['residuals']]==[(3,o) for o in DIFF]
            and delta['sha256']==NATURAL,'unexpected natural difference, see build/whole/residuals.json')


def map_check(text,symbols):
    found={}
    for i,j,name in re.findall(r'^ ([A-F0-9]{4}):([A-F0-9]{4}) +([^\s]+)',text,re.M):
        if name in ('Imp','Abs') or re.fullmatch('[A-F0-9]+H',name):
            continue
        pos=(int(i,16),int(j,16))
        require(found.setdefault(name,pos)==pos,'ambiguous map address '+name)
    original={p['name']:(s['number'],p['offset']) for s in symbols['segments'] for p in s['symbols']}
    private={}
    for name,pos in original.items():
        key=name.upper() if name.startswith('Prof') and name not in found else name
        if key in found:
            require(found[key]==pos,'moved symbol '+name)
        else:
            private[name]=pos
    require(sorted(private.values())==[(10,i) for i in range(0x1c6e,0x1d1e,16)],
            'unresolved symbols outside BALLOON mask table')
    for key,pos in BAR.items():
        require(found.get(key)==pos,'BAR cross-object placement')
    for name,i,j,length in [*FAR.values(),('FAR_BSS',9,0x7290,0x2e60),
                            ('EDIT7_DATA',8,0x8df0,28),('HIST7_DATA',8,0x8e10,78),
                            ('YARD_DATA',8,0x9f20,8),('UTIL7_DATA',8,0x9f30,2240),
                            ('HDR',10,0xc6e0,25),('MSG',10,0xc6f9,865),
                            ('PAD',10,0xca5a,2),('EPAD',10,0xca5c,1),
                            ('_BSS',10,0xca60,0x20e),('c_common',10,0xcc70,0x2e6)]:
        pattern=r'^ %04X:%04X +%05XH +%s +'%(i,j,length,name)
        require(len(re.findall(pattern,text,re.M))==1,'LINK map segment drift '+name)
    return found,private


def declarations(modules,found):
    reservations={}
    owned={}
    cursor=0xca60
    spans={9:[],10:[]}
    commons={}
    for key,m in modules.items():
        for s in m['segments']:
            if s['name']=='_BSS' and s['length']:
                if key in BSS:
                    require((cursor,s['length'])==BSS[key],'moved BSS reservation')
                    reservations[key]=[10,cursor,cursor+s['length']]
                if key=='M199.OBJ':
                    require((cursor,s['length'])==(0xcb72,128),'moved NetBIOS buffers')
                    owned[key]=[10,cursor,cursor+s['length']]
                cursor=(cursor+s['length']+1)&~1
        for c in m['commons']:
            name=c['name']
            if name=='PLOCALHEAP' and key in ('M97.OBJ','M121.OBJ'):
                require(not c['local'] and c['kind']==97 and c['count']*c['element_size']==2
                        and found[name]==(9,0x72ce),'conflicting heap declaration')
                continue
            require(not c['local'] and name in found and name not in commons,'ambiguous common '+name)
            sg,off=found[name]
            end=off+c['count']*c['element_size']
            lo,hi=(0x7290,0xa0f0) if sg==9 else (0xcc70,0xcf56)
            require((sg,c['kind']) in ((9,97),(10,98)) and lo<=off<end<=hi,'bad common extent')
            spans[sg].append((off,end))
            commons[name]=[key,sg,off,end]
    for ranges in spans.values():
        ordered=sorted(ranges)
        require(all(a[1]<=b[0] for a,b in zip(ordered,ordered[1:])),'overlapping communal')
    require(set(owned)=={'M199.OBJ'} and cursor==0xcc6e and reservations.keys()==BSS.keys() and len(commons)==434,
            'incomplete declaration order')
    return dict(commons=commons,owned_static_bss=owned,unattributed_static_bss=reservations)


def check_save(c):
    from common import cards
    sections=[x for x in c['contributions'] if x['segment']=='FILES']
    require(c['result']=='NO_COMPLETE_MATCH' and c['issues']==['FILES literal bytes differ']
            and c['fixups_equal']==c['fixups_total']==726
            and c['literal_equal']==6816 and c['literal_compared']==6828 and len(sections)==1,
            'unexpected save/load verdict')
    x=sections[0]
    require((x['original_segment'],x['original_offset'],x['length'],x['initialized_ranges'])
            ==(3,0x8e56,5734,[[0,5734]]) and [0x8e56+p for p in x['divergences']]==DIFF,
            'unexpected save/load scope')
    exact={}
    for card in cards():
        name=card['symbol']
        if name in SAVE:
            off=card['offset']
            size=card['extent']['size']
            require(card['segment']==3 and size and 0x8e56<=off<off+size<=0xa23e
                    and name in c['publics'],'save/load target extent changed')
            exact[name]=size
    require(exact.keys()==SAVE,'missing save/load publics')
    return exact


# Tentative definitions shared with the corresponding DOS code units.
# LINK checks allocation in declarations(). Keep the full code proof too.
CODE_COMMONS={
    'M6.OBJ': {'_MeDis':2},
    'M7.OBJ': {'_H_BHeal':128,'_H_RHeal':128,'_H_PDead':128,'_H_FoodA':128},
    'M213.OBJ': {'_RxTab':100},
    'M232.OBJ': {'_AntsEatenByLions':2},
    'M233.OBJ': {'_SwarmCntR':2,'_BlkWarnHealth':2,'_Cycle':2,'_FoodR':2},
}


def check_code_commons(name,rows):
    expected=CODE_COMMONS[name]
    require(len(rows)==len(expected) and all(not c['local'] and c['kind']==97 for c in rows)
            and {c['name']:c['count']*c['element_size'] for c in rows}==expected,
            'changed code-unit commons '+name)


def member_proofs(modules,inputs,env):
    require(CODE_COMMONS.keys()<=inputs.keys(),'missing code-unit commons')
    import library_match
    proofs={}
    for name,r in inputs.items():
        m=modules[name]
        slot=name if name in TABLES.union(FAR) else None
        c=library_match.compare_member(m,*env,allow_data=True,whole_slot=slot)
        if name in CODE_COMMONS:
            check_code_commons(name,m['commons'])
        elif name in BSS or m['commons']:
            require(not c and not m['publics'] and not m['fixups'] and not any(
                s['length'] and s['name']!='_BSS' for s in m['segments']),'nonempty reservation')
            proofs[name]=dict(result='MAP_RESERVATION' if name in BSS else 'MAP_COMDEF')
            continue
        require(c and not c['scaffold_segments'] and not c['helper_stand_in_calls'],'partial member '+name)
        if name=='M87.OBJ':
            c['exact_siblings']=check_save(c)
        else:
            require(c['result'] in ('CONFIRMED_MEMBER','STRONGLY_SUPPORTED_MEMBER') and
                    not c['issues'] and c['literal_equal']==c['literal_compared'] and
                    c['fixups_equal']==c['fixups_total'],'failed strict comparison '+name)
        proofs[name]={k:c[k] for k in ('result','issues','placements','fixups_equal','fixups_total',
                                        'literal_equal','literal_compared','exact_siblings') if k in c}
        proofs[name]['comparison_sha256']=sha256(json.dumps(c,sort_keys=True).encode())
        if name=='M62.OBJ':
            require(any(x['original_segment']==10 and x['original_offset']==0x1c6e
                        and x['length']>=176 and x['initialized_ranges'][0][0]==0 and
                        x['initialized_ranges'][0][1]>=176 for x in c['contributions']),
                    'missing private masks')
    return proofs



def supersede(manifest,objects,modules,private):
    """Every old target has exactly one successor, including split data donors."""
    from collections import defaultdict
    targets=defaultdict(set)
    for k,m in modules.items():
        for z in m['publics']+m['commons']:
            if not z.get('local'):
                targets[z['name']].add(k)
    for name in private:
        targets[name].add('M62.OBJ')
    active={r['identity']['sha256'] for r in objects.values()}
    require(all(r['member_sha256'] in active for r in manifest['runtime_objects']),'omitted SDK member')
    inherited=read_json(ROOT/'evidence/recovery/provenance.json')['entries']
    replaced={}
    for row in manifest['game_objects']:
        label=row['symbol']
        old=row['identity']['sha256']
        require(len(targets[label])==1,'missing or ambiguous successor '+label)
        new,=targets[label]
        digest=objects[new]['identity']['sha256']
        if old in active:
            require(old==digest,'active partial donor '+label)
            continue
        donor=replaced.setdefault(old,dict(source=row['receipt']['source'],to={}))
        donor['to'][label]=new
        if label in inherited:
            donor.setdefault('inherited',{})[label]=inherited[label]
    for key,count in [('M61.OBJ',20),('M247.OBJ',3),('M243.OBJ',1)]:
        require(sum(key in row['to'].values() for row in replaced.values())==count,
                'changed supersession scope '+key)
    require(not (SAVE|{'_SaveGame'}) & {r['symbol'] for r in manifest['game_objects']},
            'reassess save/load baseline')
    return replaced


def dependencies():
    paths=[SPEC,link.SPEC,link.SOURCE/'GAME.RSP',link.SOURCE/'GAME.DEF',ROOT/'layout/pack6.json',
           ROOT/'layout/compiler-profiles.json',ROOT/'layout/toolchain.json',ROOT/'src/recovery.json',
           ROOT/'layout/runtime-ownership.json',ROOT/'evidence/recovery/provenance.json']
    paths.extend(ROOT/r['source'] for r in read_json(SPEC).values())
    return dict(pins={relative(p):identity(p) for p in paths},rc=link.rc31.source(link.rc31.SCRIPT))


def prove(work,compiled,manifest,inputs,objects,built,delta):
    import zi_batch,sdk_runtime
    exact_except_save(delta)
    rc=link.rc31.prove(fixture('SIMANTW.EXE'),built,link.rc31.SCRIPT.read_bytes())
    env=zi_batch.environment()
    found,private=map_check((work/'GAME.MAP').read_text('latin1'),env[2])
    modules={}
    for key,obj in objects.items():
        require(identity(work/key)==obj['identity'],'object changed during LINK')
        parse=sdk_runtime.parse if 'member_sha256' in obj else omf.parse
        modules[key]=parse((work/key).read_bytes())
    layout=declarations(modules,found)
    # Donor gaps and the caption tail coincide with alignment or natural zero fill.
    for sg,start,end in [(8,0x8e0c,0x8e10),(8,0x8e5e,0x9390),(8,0x9f28,0x9f30),
                         (10,0xb90d,0xb914),(10,0xca5d,0xca60)]:
        base=env[1]['segments'][sg-1]['file_offset']
        require(built[base+start:base+end]==bytes(end-start),'changed donor or message tail')
    replacements=supersede(manifest,objects,modules,private)
    verdicts=member_proofs(modules,inputs,env)
    for key,r in inputs.items():
        rec=compiled[key]
        require(rec['input']==identity(ROOT/r['source']),'changed source '+key)
        log=rec.get('log','')
        restarts=re.findall(r'warning C4713: (\w+): INTERNAL COMPILER ERROR; restarting',log)
        require(restarts==RESTARTS.get(key,[]) and len(re.findall(r'\bwarning\b',log,re.I))==len(restarts),
                'unreviewed compiler warning '+key)
        if 'steering' in r:
            rec['steering']=r['steering']
            rec['provenance']='KNOWN_DIFFERENCE' if key=='M87.OBJ' else 'EXACT_STEERED'
        rec['verification']=verdicts[key]
    return dict(version=1,dependencies=dependencies(),replaces=replacements,
                order=list(objects),objects={k:v['identity'] for k,v in objects.items()},
                compiled=compiled,layout=layout,private_masks=private,resources=rc,
                natural=delta,open=['_SaveGame'],whole_executable_build=False)


def installed():
    if not ADMISSION.is_file():
        return None
    proof=read_json(ADMISSION)
    require(proof['dependencies']==dependencies(),'stale whole admission')
    exact_except_save(proof['natural'])
    require(proof['open']==['_SaveGame'] and not proof['whole_executable_build'] and
            set(proof['compiled']['M87.OBJ']['verification']['exact_siblings'])==SAVE,
            'incorrect whole credit')
    return proof


def execute(*,propose=False):
    import verify_recovery,image
    compiler_profiles.validate()
    previous=installed()
    require(bool(previous)!=propose,'use --verify-only or --admit before first canonical build')
    manifest=read_json(ROOT/'build/recovered/manifest.json')
    verify_recovery.verify(manifest=manifest,publish=False)
    legacy=image.build(write=False,debt=True,legacy=True)
    require(legacy['status']=='HYBRID_EXACT' and not legacy['claim_conflicts']['bytes'],
            'baseline admission failed')
    start=dependencies()
    inputs=read_json(SPEC)
    OUT.mkdir(exist_ok=True,parents=True)
    with tempfile.TemporaryDirectory(dir=OUT) as tmp:
        work=Path(tmp)
        compiled=construct_sources(inputs,work)
        objects,built,delta=build_bound(work,manifest,inputs)
        proof=prove(work,compiled,manifest,inputs,objects,built,delta)
        proof=json.loads(json.dumps(proof))
        require(proof['dependencies']==start,'whole inputs changed during proof')
        open_sites={i for r in legacy['intervals'].get('GAME_CODE',[]) if r['label']=='_SaveGame'
                    for i in range(r['start'],r['end'])}
        require(all(r['file_offset'] in open_sites for r in delta['residuals']),
                'whole difference is already owned')
        if previous is not None:
            require(proof==previous,'replay disagrees with whole admission')
        from publication import atomic_bytes,atomic_json
        atomic_bytes(OUT/'SIMANTW.EXE',built)
        atomic_json(OUT/'admission.json',proof)
        print(json.dumps(dict(inputs=len(objects),superseded=len(proof['replaces']),
            different_bytes=delta['different_bytes'],residuals='build/whole/residuals.json',
            uncredited_function='_SaveGame',debt=dict(LINK=0,RESOURCES=0,GAME_CODE=12),
            projection=propose,whole_executable_build=False)))
        return proof


def command(args):
    import publication
    with publication.publication_lock():
        if args.admit:
            publication.recover()
        else:
            for journal in (publication.JOURNAL,ROOT/'build/zi-batch/transaction.json'):
                if journal.exists():
                    require(read_json(journal)['status']!='PREPARED','unfinished publication')
        proof=execute(propose=args.verify_only or args.admit)
        if args.admit:
            # One atomic activation point for the entire successor graph. The
            # old member bank is immutable and is still verified independently.
            require(not ADMISSION.exists(),'whole recipe already active')
            ADMISSION.parent.mkdir(parents=True,exist_ok=True)
            publication.atomic_json(ADMISSION,proof)


def totals(baseline,proof):
    exact=proof['compiled']['M87.OBJ']['verification']['exact_siblings']
    require(set(exact)==SAVE and baseline['game_functions']==1130,'different game baseline')
    return dict(baseline,game_functions=baseline['game_functions']+len(exact),
                game_code_bytes=baseline['game_code_bytes']+sum(exact.values()),
                phase='NATURAL_BUILD_WITH_KNOWN_DIFFERENCE',whole_executable_build=False,
                open=['_SaveGame'],natural_differences=12)
