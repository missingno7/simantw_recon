"""Replace three intersecting LZSS recipes as one transaction, with two DATA donors."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys

from common import ROOT, fixture, identity, read_json, write_json
import image
import intake_scratch
import integrate
import library_match
import mapsym
import ne
import omf
import ownership_transfer as transfer
import promote
import publication
from unit_transaction import merge, trial
from verify_recovery import verify

require = integrate.require
SOURCES = {
    'Pack': ('masm600', '156b3190fa9e267ac4f7392a1c31a107c88f3f76d48a6b5fa4d265dbe8b8e465'),
    'Unpack': ('masm600', 'b1bdc38e431966bc5f63a860957032efc0763da576fdf6feb8572ab4d82a5d55'),
    'Tree': ('masm500', '85404aad34e5bbc1d6c04ef2a067254f617987838745a9c123dba520a3872537'),
}
OLD = {'8c890c5995611f2d1928322ee10f38cba161e8ed26e12d68f1baf996d0dbcc70',
       '8b4719d95f2a75507921a7510bb2e7c13182983db62e7826ac31ee1f7f2851a6',
       '55185b6e1d40178b7cf973b1af8f38c12a99c346e43873e2d94f7a5611eddcfc'}
DONORS = {'_pack_threshold': '85bafb892cb481d0ebc0419a4e0783b36ba9a898c1fddc8e2c428e0d46e3d0ce',
          '_unpackHandle': '0851d007d0cb1bba0dd0927fdd0eae830e7ec584e6760e9658d41f57f886aefa'}


def check_scope(rows, groups):
    old = {n for n, r in rows.items() if r['identity']['sha256'] in OLD}
    names = [name for group in groups for name in group]
    require(len(names) == len(old) == 14 and set(names) == old, 'partial or duplicate assembly replacement')
    for n, digest in DONORS.items():
        require(rows[n]['identity']['sha256'] == digest, 'changed donor ' + n)


def check_reservations(reservations):
    require(reservations == [(10, 0xCC28, 42, '_BSS')], 'unexpected private reservation')


def candidates(publish):
    checked = []
    for name, (version, digest) in SOURCES.items():
        src = ROOT / 'build' / (name + '.asm')
        require(identity(src)['sha256'] == digest, 'unreviewed ' + name)
        outcome = promote.promote_asm_module(src, verify_only=True, assembler_version=version)
        proof = read_json(ROOT / outcome['evidence'])
        require(proof['verify_only'] and proof['admitted'] and proof['source_identity'] == identity(src),
                'invalid assembly preflight')
        checked.append(trial(proof))
    if not publish:
        return checked
    collected = []
    for expected, _ in checked:
        # Use the same admission path as --asm-module, collecting rather than
        # committing a partial replacement. Only the validated union can land.
        spec = expected['assembler']
        promote.admit(expected['id'].rsplit('-', 1)[0], None, (ROOT / expected['source']).read_bytes(),
                      spec['flags'], None, expected['semantic_summary'], False, language='asm',
                      assembler_version=spec['name'], rework=True, collect=collected)
        actual, _ = collected[-1]
        require(all(json.loads(json.dumps(actual[k])) == expected[k] for k in ('id', 'publics', 'source_identity', 'comparison', 'assembler'))
                and actual['receipt']['object_identity'] == expected['receipt']['object_identity'],
                'fresh assembly drift')
    return collected


def stage(publish=False):
    require((ROOT / 'build/request.json').is_file() and Path(os.environ['TMP']).resolve() == ROOT
            and read_json(ROOT / 'build/request.json') == ['lzss'], 'isolated stage required')
    require(not publish or os.environ.get('SIMANTW_WORKER') == 'supervisor', 'supervisor only')
    manifest = read_json(ROOT / integrate.MANIFEST)
    ledger = read_json(ROOT / 'src/recovery.json')
    before = image.build(debt=True, write=False)
    rows = {r['symbol']: r for r in manifest['game_objects']}
    targets = dict(ledger['targets'])
    jobs = candidates(publish)
    check_scope(rows, [p['publics'] for p, _ in jobs])
    raw = fixture('SIMANTW.EXE')
    exe = ne.parse(raw)
    symbols = mapsym.parse(fixture('SIMANTW.SYM'))
    imports = library_match.import_symbols(ROOT / 'toolchain/sdk300/WLIB/LIBW.LIB')

    def measure(row, positions, holes):
        module = omf.parse((ROOT / row['object']).read_bytes())
        cmp, placed = image.regenerate(module, raw, exe, symbols, imports)
        for part in cmp['contributions']:
            if not part['initialized_ranges']:
                holes.append((part['original_segment'], part['original_offset'], part['length'], part['segment']))
        merge(positions, placed)
        return placed

    previous, incoming, holes = {}, {}, []
    old_rows = {r['identity']['sha256']: r for r in rows.values()}
    for digest in OLD:
        measure(old_rows[digest], previous, holes)
    check_reservations(holes)
    records, holes = [], []
    for proof, entries in jobs:
        receipt = proof['receipt']
        receiver = receipt['object_identity']['sha256']
        placed = measure(entries[0], incoming, holes)
        if '_Unpack' in proof['publics']:
            for name, digest in DONORS.items():
                donor = measure(rows[name], previous, holes)
                require(donor.keys() <= placed.keys(), 'partial donor')
                records.append(transfer.transfer(Path(targets[name]['source']).stem, digest, receiver,
                                                 donor, placed, set()))
        for entry in entries:
            name = entry['symbol']
            rows[name] = entry
            targets[name] = dict(proof['targets'][name], language='asm', source=receipt['source'],
                                 flags=receipt['flags'], assembler=receipt['assembler'])
    check_reservations(holes)
    require(previous == incoming, 'initialized bytes or loader roles changed')
    replacement = dict(manifest, game_objects=list(rows.values()))
    staged = dict(ledger, targets=targets, unit_transfers=ledger.get('unit_transfers', []) + records)
    verified = verify(replacement, targets, publish=False)
    after = image.build(debt=True, write=False, recovery=staged, manifest=replacement)
    integrate.check_ranges(previous, incoming, exe, before, after)
    result = dict(before=integrate.totals(ledger['targets'], before), after=integrate.totals(targets, after),
                  transfers=records, initialized=transfer.ranges(incoming), files=[])
    require(result['before'] == result['after'] and not result['after']['conflicts'], 'ownership drift')
    if publish:
        for proof, entries in jobs:
            name = 'evidence/recovery/promotions/' + proof['id'] + '.json'
            proof['ownership_audit'] = dict(transfers=records, initialized=result['initialized'])
            proof['proof_tools']['tools/lzss_package.py'] = identity(ROOT / 'tools/lzss_package.py')
            proof['image'] = dict(status=after['status'], owned=after['owned'], debt_total=after['debt_total'],
                                  claim_conflicts=0)
            write_json(ROOT / name, proof)
            promote.record_provenance(proof['publics'], proof['id'])
            r = proof['receipt']
            result['files'].extend([name, proof['source'], entries[0]['object'], r['source_snapshot'], r['object']])
    integrate.validate_projection(result, staged, replacement, verified)
    write_json(ROOT / 'build/lzss-result.json', result)


def main():
    parser = argparse.ArgumentParser(allow_abbrev=False)
    parser.add_argument('folder', type=Path)
    parser.add_argument('--publish', action='store_true')
    args = parser.parse_args()
    require(not args.publish or os.environ.get('SIMANTW_WORKER') == 'supervisor', 'supervisor only')
    with publication.publication_lock():
        require(not publication.JOURNAL.exists() or read_json(publication.JOURNAL)['status'] != 'PREPARED',
                'pending publication')
        original = integrate.baseline()
        with intake_scratch.stage_directory() as tmp:
            dest = Path(tmp)
            integrate.snapshot(dest, True)
            for name in SOURCES:
                f = name + '.asm'
                shutil.copyfile(args.folder / f, dest / 'build' / f)
            write_json(dest / 'build/request.json', ['lzss'])
            env = dict(os.environ, SIMANT_COMPILER_REFERENCE='1', TMP=tmp, TEMP=tmp, TMPDIR=tmp,
                       PYTHONDONTWRITEBYTECODE='1')
            subprocess.run([sys.executable, '-B', '-c',
                            "import sys; sys.path.insert(0,'tools'); import lzss_package as p; p.stage(sys.argv[1]=='1')",
                            str(int(args.publish))], cwd=dest, env=env, check=True)
            result = read_json(dest / 'build/lzss-result.json')
            require(integrate.baseline() == original, 'canonical inputs changed')
            if args.publish:
                files = result['files']
                require(len(set(files)) == len(files) == 15 and not any((ROOT / f).exists() for f in files),
                        'artifact collision')
                integrate.install(dest, files + [integrate.PROVENANCE, 'docs/image.json', 'build/image/ledger.json',
                                                 'build/image/SIMANTW.EXE'], 'LZSS')
            print(result)


if __name__ == '__main__':
    main()
