"""Verify built recovery artifacts separately from construction."""
from common import ROOT,read_json,write_json,fixture,identity,FormatError
from compiler import validate_receipt
import sdk_runtime
import assembler
from matcher import compare
from recovery_gate import check_member,check_coverage,check_data_member
from library_match import compare_member,import_symbols
import omf,ne,mapsym
from verification_report import pack_report

def verify(manifest=None,recipes=None,publish=True):
    if manifest is None:manifest=read_json(ROOT/'build/recovered/manifest.json')
    if recipes is None:recipes=read_json(ROOT/'src/recovery.json')['targets']
    if len(manifest['game_objects'])!=len(recipes):raise FormatError('duplicate or incomplete game manifest')
    raw=fixture('SIMANTW.EXE');n=ne.parse(raw);s=mapsym.parse(fixture('SIMANTW.SYM'))
    imports=import_symbols(ROOT/'toolchain/sdk300/WLIB/LIBW.LIB');game=[];runtime=[];validated_locks=set();members={}
    good={'FUNCTION_MATCH','CONFIRMED_MEMBER','STRONGLY_SUPPORTED_MEMBER'}
    for row in manifest['game_objects']:
        if identity(ROOT/row['object'])!=row['identity']:raise FormatError('changed built object')
        target=recipes[row['symbol']]
        if target.get('zi_trial') and row['identity']['sha256']!=target['zi_object']:
            raise FormatError('different /Zi object from audited migration')
        language=target.get('language','c')
        if language=='asm':
            assembler.validate_receipt(row['receipt'])
        else:
            validate_receipt(row['receipt'],validated_locks)
        if row['identity']!=row['receipt']['object_identity']:raise FormatError('object differs from compile receipt')
        if language=='asm':
            if row['receipt']['source']!=target['source'] or row['receipt']['flags']!=target['flags'] or row['receipt'].get('assembler')!=target.get('assembler'):
                raise FormatError('stale assembler recipe')
        elif row['receipt']['source']!=target['source'] or row['receipt']['flags']!=target['flags'] or row['receipt']['compiler']!=target['compiler']:
            raise FormatError('stale build recipe')
        # The cache belongs to this verify() call, with one fixture, symbol
        # table, import map and recipe set. All row and receipt checks above
        # still run. A repeated public saves only parsing and whole-object
        # comparison, never that public's address and coverage checks.
        method=target['comparison']
        if method in ('member','data_member'):
            key=(method,row['identity']['sha256'],target['source'],language,
                 row['receipt']['source_identity']['sha256'],tuple(target['flags']),
                 row['receipt'].get('toolchain_lock_sha256'),bool(target.get('scaffold')))
            if key not in members:
                m=omf.parse((ROOT/row['object']).read_bytes())
                if language == 'c' and ('/Zi' in target['flags']) != ('codeview' in m):
                    raise FormatError('recipe CodeView stream mismatch')
                if method=='data_member':
                    result=check_data_member(m,raw,n,s,imports,{k:v for k,v in recipes.items() if v['source']==target['source']})
                else:
                    result=check_member(m,raw,n,s,imports,{row['symbol']:target},scaffold=key[-1])
                members[key]=(m,result)
            else:
                m,result=members[key]
                if method=='member':
                    check_coverage(m,s,{row['symbol']:target},scaffold=key[-1])
        else:
            m=omf.parse((ROOT/row['object']).read_bytes())
            result=compare(m,raw,n,s,dict(target,symbol=row['symbol']))
        if not result or result['result'] not in good:raise FormatError('recovery mismatch '+row['symbol'])
        game.append(dict(symbol=row['symbol'],source=target['source'],object=row['object'],receipt=row['receipt'],comparison=result,size=target['size']))
    ledger=read_json(ROOT/'layout/runtime-ownership.json')
    if len(manifest['runtime_objects'])!=len(ledger['members']):raise FormatError('incomplete runtime build')
    for row,member in zip(manifest['runtime_objects'],ledger['members']):
        if identity(ROOT/row['object'])!=row['identity'] or row['identity']['sha256']!=member['member_sha256']:raise FormatError('changed runtime member')
        if row['member']=='profc.asm':
            from zi_batch import PROFC,PROFC_NEW,PROFC_PIN
            if row['member_sha256']==PROFC_NEW:
                if (member['library']!=PROFC or row['library']!=PROFC
                        or identity(ROOT/PROFC)!=member['library_identity']
                        or member['library_identity']['sha256']!=PROFC_PIN
                        or (ROOT/row['object']).read_bytes() not in omf.library_modules((ROOT/PROFC).read_bytes())):
                    raise FormatError('profiler is not the pinned SDK 3.10 member')
        result=compare_member(sdk_runtime.parse((ROOT/row['object']).read_bytes()),raw,n,s,imports,allow_data=True)
        if not result or result['result'] not in good:raise FormatError('runtime mismatch '+row['member'])
        runtime.append(dict(member=row['member'],object=row['object'],identity=row['identity'],comparison=result))
    if set(row['symbol'] for row in game)!=set(recipes):raise FormatError('incomplete game build')
    code=[r for r in game if recipes[r['symbol']].get('kind')!='DATA'];data=[r for r in game if recipes[r['symbol']].get('kind')=='DATA']
    report=dict(phase='MATCHED_OBJECT_RECOVERY',game_functions=len(code),game_code_bytes=sum(r['size'] for r in code),game_data_symbols=len(data),game_data_bytes=sum(r['size'] for r in data),
                runtime_members=len(runtime),runtime_code_bytes=ledger['unique_code_bytes'],whole_executable_build=False,game=game,runtime=runtime)
    if publish:
        # The detailed report is derived output; only the compact totals are versioned.
        write_json(ROOT/'build/recovery/verified-objects.json',pack_report(report))
        import whole_build
        compact={k:v for k,v in report.items() if k not in ('game','runtime')}
        proof=whole_build.installed()
        if proof:
            compact=whole_build.totals(compact,proof)
            print('Whole admission has 12 known differences in _SaveGame. No complete member credit.')
        write_json(ROOT/'docs/progress.json',compact)
        print('Verified',report['game_functions'],'recovered game functions,',report['game_data_symbols'],'data symbols and',len(runtime),'complete historical runtime members')
    return report

def main():return verify()

if __name__=='__main__':main()
