"""Add reviewed SDK member sets in one validated transaction per set."""
import argparse
import os
from pathlib import Path
import subprocess
import sys

import image
import integrate
import intake_scratch
import library_match as lm
import mapsym
import ne
import omf
import publication
import sdk_runtime
import sdk_cdata
from common import ROOT, FormatError, fixture, identity, read_json, relative, sha256, write_json
from verify_recovery import verify

CAT = 'layout/runtime-ownership.json'
MANIFEST = 'build/recovered/manifest.json'
PLAN = {'clean': [('LLIBCW',
            33,
            '215474abd1dd373904d2f98a104d74b17457278fb4a6d1d088d58a14fbebe487'),
           ('LLIBFPW',
            17,
            '39a32314a274eae1fe4392edbb5947d908875a31159d63d2cac078eae2e35c21'),
           ('LLIBFPW',
            22,
            '88c1dbfb0b30f644a99eb8d477dddebd2958bd26e1cfa20919805db724b6ad67'),
           ('LLIBFPW',
            69,
            '5301e7b6be3168a653b1898b0e8942363bdc44f8ee2b4453482d3b4237633832')],
 'returns': [('LLIBCW',
              77,
              'a9fb2fc082fa313e3bda8f9356227c6516dfe1c252eb2e5c7790f3d403318bee'),
             ('LIBH',
              8,
              'f79431ca0a0a0d6d62049af8c1dac37fece8b6e67fa593326e6e3016fa7fd17e'),
             ('LIBH',
              9,
              'd8822a76aac196541594109c77e8a91f4252d211d3e15096f9731dbd745a89dc'),
             ('LIBH',
              10,
              'dd8936d0d7bf0d4d042f0d47be1457a08dcdbe5c9a72bcae6ef623b7b6ae1591'),
             ('LIBH',
              14,
              'bdf37d3e13ce899522f9dbed9578cd2bb6f9d15e37ce05e2dc0acb277060f59a'),
             ('LIBH',
              21,
              'f3f49613336319e4ae671f45ade59f550dd058d010c53bdea7fafdbb05f1d50b')],
 'messages': [('LLIBCW',
               3,
               'e85544d4d297a20e15cb6b515068f99fd3fc6dcd6b66b1c52a6501658f17d6e0'),
              ('LLIBCW',
               4,
               '7c6d3419d89083e30fa0156f660c6b1b899af5244bb8c10906dd0f095519f19c'),
              ('LLIBCW',
               9,
               '59e70e4bc4eb5ed7ef0ce6924ecb1b73951019c62ae9783aa2140a58e1ed6ed1'),
              ('LLIBFPW',
               34,
               'ec7f361494d0d18584403736aa6238ac5186d6ab067d78bf7014be135f975d3f'),
              ('LLIBFPW',
               47,
               '0aa310f6d40a430f924bc20579ddc6bdc353e7d73c8fc872f68d43b2c354d87e')],
 'vectors': [('LLIBFPW', 50, '927f70f0365152dfce04720b787f81ba7bd786a05df7d1fb8e0c9bcd1e9c01be'),
             ('LLIBFPW', 55, '3b58db44e2a8edb1c402056cf3907a80960dafa5cb4615dc90854a8f55e6a84c'),
             ('LLIBCW', 25, '3f282e819bfa93fd9587ddd3978dc7a40695ba767652caaf32188bf01f2b7c24')],
 'syserr': [('LLIBCW',
             188,
             'e69df544dd5695d067f6701d3784a3f6643e47c1c2be0d8f3a8618916e6355a9')]}
PLAN['cdata'] = [('LLIBFPW', 8, sdk_cdata.FIXUPS)]
RETIRE = {'messages': '__caption', 'syserr': '_sys_errlist'}
GAINS = {'clean': 3134, 'returns': 521, 'messages': 651, 'syserr': 310, 'vectors': 65}


GAINS['cdata'] = 8


def require(ok, msg):
    if not ok:
        raise FormatError(msg)


def extract(library, index, digest):
    data = (ROOT / library).read_bytes()
    lock = read_json(ROOT / 'layout/toolchain.json')['files']
    require(identity(ROOT / library) == lock[library] and sha256(data) == lock[library]['sha256'],
            'SDK library identity changed')
    members = list(omf.library_modules(data))
    require(0 <= index < len(members) and sha256(members[index]) == digest, 'SDK member identity changed')
    return members[index]


def retire(ledger, manifest, symbol):
    targets = ledger['targets']
    old = targets[symbol]
    require(old.get('kind') == 'DATA' and old.get('comparison') == 'data_member'
            and [k for k, v in targets.items() if v['source'] == old['source']] == [symbol],
            'expected a complete standalone data object')
    rows = manifest['game_objects']
    row, = [r for r in rows if r['symbol'] == symbol]
    require(sum(r['object'] == row['object'] for r in rows) == 1, 'shared object')
    rows.remove(row)
    del targets[symbol]
    return dict(symbol=symbol, target=old, object_identity=row['identity'])


def guard_chains(prior_rows, retired, new, raw, exe, symbols, imports):
    """The image ledger counts selector chains as LINK, not object claims."""
    added = {key for key, (_, chain) in new.items() if chain and key not in retired}
    if not added:
        return
    for row in {row['identity']['sha256']: row for row in prior_rows}.values():
        path = ROOT / row['object']
        require(identity(path) == row['identity'], 'prior object changed')
        mod = (sdk_runtime.parse if 'member_sha256' in row else omf.parse)(path.read_bytes())
        _, placed = image.regenerate(mod, raw, exe, symbols, imports)
        shared = added.intersection(placed)
        if shared:
            raise FormatError('new selector overlap at %04X:%04X' % min(shared))


def stage(name):
    require((ROOT / intake_scratch.MARK).exists() and not (ROOT / '.git').exists()
            and Path(os.environ.get('TMP', '')).resolve() == ROOT, 'private stage required')
    cat = read_json(ROOT / CAT)
    ledger = read_json(ROOT / 'src/recovery.json')
    manifest = read_json(ROOT / MANIFEST)
    verify(manifest, ledger['targets'], publish=False)
    before = image.build(debt=True, write=False)
    raw = fixture('SIMANTW.EXE')
    exe = ne.parse(raw)
    symbols = mapsym.parse(fixture('SIMANTW.SYM'))
    imports = lm.import_symbols(ROOT / 'toolchain/sdk300/WLIB/LIBW.LIB')
    require(cat['fixture_sha256'] == sha256(raw), 'wrong SDK ledger fixture')
    evidence = 'evidence/recovery/runtime/' + name + '.json'
    require(not (ROOT / evidence).exists(), 'existing SDK package')
    audit = dict(package=name, originals=len(cat['members']), members=[], before=before['debt_total'])
    files = []
    retired = {}
    if name in RETIRE:
        symbol = RETIRE[name]
        old, = [r for r in manifest['game_objects'] if r['symbol'] == symbol]
        _, retired = image.regenerate(omf.parse((ROOT / old['object']).read_bytes()), raw, exe, symbols, imports)
        audit['replaced'] = retire(ledger, manifest, symbol)
    seen = {m['member_sha256'] for m in cat['members']}
    prior_rows = manifest['game_objects'] + manifest['runtime_objects']
    new = {}
    for lib, index, digest in PLAN[name]:
        library = 'toolchain/sdk300/CLIB/' + lib + '.LIB'
        require(digest not in seen, 'member already owned')
        seen.add(digest)
        data = extract(library, index, digest)
        module = sdk_runtime.parse(data)
        cmp, placed = image.regenerate(module, raw, exe, symbols, imports)
        require(cmp['result'] in ('CONFIRMED_MEMBER', 'STRONGLY_SUPPORTED_MEMBER')
                and not cmp['issues'] and not cmp.get('scaffold_segments')
                and not cmp.get('helper_stand_in_calls'), 'incomplete SDK member')
        for k, v in placed.items():
            require(not v[1] or k not in new, "duplicate SDK selector")
            require(new.setdefault(k, v) == v, 'inconsistent SDK members')
        ranges = [dict(segment=c['original_segment'], offset=c['original_offset']+a, size=z-a)
                  for c in cmp['contributions'] if c['segment'] == '_TEXT'
                  for a, z in c['initialized_ranges']]
        member = dict(library=library, library_identity=identity(ROOT / library),
                      member=module['name'], member_sha256=digest, code_ranges=ranges,
                      status='CONFIRMED' if cmp['result']=='CONFIRMED_MEMBER' else 'STRONGLY SUPPORTED',
                      publics=[p['name'] for p in module['publics'] if not p.get('local')],
                      evidence=evidence, scope='REUSE_HISTORICAL_OBJECT')
        path = 'build/recovered/crt%03d.obj' % len(cat['members'])
        require(not (ROOT / path).exists(), 'would overwrite ' + path)
        (ROOT / path).write_bytes(data)
        files.append(path)
        cat['members'].append(member)
        manifest['runtime_objects'].append(dict(library=library, member=module['name'],
            member_sha256=digest, object=path, identity=identity(ROOT / path)))
        audit['members'].append(dict(index=index, member=member, comparison=cmp))
    cat['unique_code_bytes'] = len({(r['segment'], p) for m in cat['members'] for r in m['code_ranges']
                                    for p in range(r['offset'], r['offset']+r['size'])})
    if name == 'messages':
        import sdk_messages
        sdk_messages.preserve_tail(audit, ledger, retired, new)
    if name == 'cdata':
        # The whole-image fold independently requires the original and new
        # combine-6 proofs. Exclude only the verified common intersection
        # from the gain and overlap calculation below.
        old, = [r for r in prior_rows if r['identity']['sha256'] == sdk_cdata.CRT]
        _, previous = image.regenerate(sdk_runtime.parse((ROOT / old['object']).read_bytes()),
                                       raw, exe, symbols, imports)
        common = previous.keys() & new.keys()
        require(len(common) == 2 and all(previous[k] == new[k] == (0, False) for k in common),
                'invalid CDATA common')
        retired = {k:previous[k] for k in common}
    guard_chains(prior_rows, retired, new, raw, exe, symbols, imports)
    write_json(ROOT / CAT, cat)
    write_json(ROOT / MANIFEST, manifest)
    write_json(ROOT / 'src/recovery.json', ledger)
    after = image.build(debt=True, write=False)
    integrate.check_ranges(retired, new, exe, before, after)
    require(before['debt_total'] - after['debt_total'] == GAINS[name], 'unexpected package gain')
    require(not before['claim_conflicts']['bytes'] and not after['claim_conflicts']['bytes'], 'overlap')
    audit['after'] = after['debt_total']
    write_json(ROOT / evidence, audit)
    print(name, before['debt_total'], after['debt_total'], flush=True)
    subprocess.run([sys.executable, '-B', 'tools/validate.py'], cwd=ROOT, check=True)
    validation = read_json(ROOT / 'build/validation/report.json')
    require(validation['passed'] and validation['image']['debt_total'] == audit['after']
            and validation['image']['status'] == 'HYBRID_EXACT'
            and validation['recovery']['runtime_members'] == len(cat['members']), 'validation drift')
    write_json(ROOT / 'build/sdk-result.json', dict(package=name, new=files+[evidence], before=audit['before'],
        after=audit['after'], tests=validation['tests'], progress=validation['recovery']))


def main():
    parser = argparse.ArgumentParser(allow_abbrev=False)
    parser.add_argument('package', choices=PLAN)
    parser.add_argument('--publish', action='store_true')
    args = parser.parse_args()
    require(not args.publish or os.environ.get('SIMANTW_WORKER') == 'supervisor', 'supervisor only')
    with publication.publication_lock():
        require(not publication.JOURNAL.exists() or read_json(publication.JOURNAL)['status'] != 'PREPARED',
                'pending publication')
        original = integrate.baseline(), identity(ROOT / CAT)
        with intake_scratch.stage_directory() as tmp:
            dest = Path(tmp)
            integrate.snapshot(dest, True)
            env = dict(os.environ, SIMANT_COMPILER_REFERENCE='1', TMP=tmp, TEMP=tmp, TMPDIR=tmp, PYTHONDONTWRITEBYTECODE='1')
            subprocess.run([sys.executable, '-B', '-c',
                "import sys; sys.path.insert(0,'tools'); import runtime_package; runtime_package.stage(sys.argv[1])",
                args.package], cwd=dest, env=env, check=True)
            result = read_json(dest / 'build/sdk-result.json')
            require(original == (integrate.baseline(), identity(ROOT / CAT)), 'checkout changed')
            require(result['package'] == args.package and all(not (ROOT / f).exists() for f in result['new']),
                    'output collision')
            if args.publish:
                integrate.install(dest, result['new'] + [CAT, 'docs/image.json', 'build/image/ledger.json',
                                  'build/image/SIMANTW.EXE'], 'runtime-' + args.package)
            print(result)


if __name__ == '__main__':
    main()
