"""Supervisor intake for a whole reviewed component. Default is a private rehearsal.

    python tools/integrate.py SRC.c --component OBJECT --extra /Ob2 --reason TEXT
    python tools/integrate.py SRC.c --component FIRST [--through LAST] --profile unit --reason TEXT

Use --also COMPONENT=SOURCE to stage another complete component with
the same reason and provenance. --supersede ID[,ID] explicitly requests
receipt-bound historical ownership changes. IDs are exact source stems.

Run --clean alone to remove retained failures and unreferenced intake outputs.
The existing tools resolve ROOT from their own file locations. Run them in a
private build tree, including their locks, DOS volumes and compiler cache.
Only a supervisor publication installs the validated outputs under the live lock.
"""
import sdk_runtime
import argparse
from contextlib import nullcontext
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import intake_scratch

if __name__ == '__main__':
    sys.dont_write_bytecode = True

import compiler_profiles as profiles
import image
import library_match
import mapsym
import ne
import omf
import publication
import tu_assembly
import unit_owner
from common import ROOT, FormatError, fixture, identity, read_json, recipes, relative, sha256, write_json


WORK = ROOT / 'build/workers/i-integrate'
MANIFEST = 'build/recovered/manifest.json'
CATALOG = 'layout/compiler-profiles.json'
PROVENANCE = 'evidence/recovery/provenance.json'


def require(condition, message):
    if not condition:
        raise FormatError(message)


def snapshot(dest, full):
    """Include actual receipt inputs, even when build/recovered has another copy."""
    trees = ['tools', 'src', 'layout', 'assets', 'build/recovered', 'build/link/admissions',
             'build/resources/admissions', 'toolchain/win31/WINDOWS', 'toolchain/msc700',
             'toolchain/sdk300', 'toolchain/dosbox-x/bin/x64/Release', 'toolchain/analysis']
    if full:
        trees += ['tests', 'docs', 'evidence']
    else:
        trees += ['evidence/' + name for name in ('topology', 'symbols', 'disassembly', 'experiments')]
    def exclude(directory, names):
        # Reviewed specs and unit sources are inputs. Old searches and
        # generated comparison transcripts are not inputs to a fresh trial.
        path = Path(directory)
        if path.parent == ROOT / 'evidence/recovery/units':
            return [n for n in names if n == 'test' or n.startswith('slots_') or n == 'harmonize']
        return shutil.ignore_patterns('__pycache__', '*.tmp')(directory, names)

    for tree in trees:
        shutil.copytree(ROOT / tree, dest / tree, ignore=exclude)
    paths = set(read_json(dest / 'layout/toolchain.json')['files'])
    paths.update(r['library'] for r in read_json(dest / MANIFEST)['runtime_objects'])
    if full:
        # library_match reads the admitted x8fout placement during validation.
        paths.add('build/recovery/verified-objects.json')
        if (ROOT / 'evidence/recovery/whole/build.json').is_file():
            paths.add('toolchain/sdk310/RESTOOLS/RC.EXE')
    for row in read_json(dest / MANIFEST)['game_objects']:
        receipt = row['receipt']
        paths.update(receipt[k] for k in ('object', 'source_snapshot', 'configuration') if k in receipt)
    if not full:
        ledger = read_json(dest / 'src/recovery.json')
        paths.update(ledger[k]['promotion_evidence'] for k in ('link', 'resources') if k in ledger)
    for name in paths:
        path = dest / name
        require(path.resolve().is_relative_to(dest), 'unsafe snapshot input ' + name)
        if not path.exists():
            path.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(ROOT / name, path)


def control(source, segment, parent, extra, negative=False, allow_neutral=False, replay_code=False):
    label = parent if allow_neutral else (extra or 'profile')
    out = ROOT / 'build/controls' / Path(source).parent.name / label.lstrip('/')
    args = [sys.executable, '-B', 'tools/unit_check.py', source, '--segment', segment,
            '--profile', parent, '--real', '--out', out]
    if extra:
        args += ['--extra', extra]
    run = subprocess.run(args, cwd=ROOT, capture_output=True, text=True, errors='replace')
    require(run.returncode in (0, 1), label + ' tool error: ' + run.stderr + run.stdout[-800:])
    path, = out.glob('unit-*/results.json')
    result = read_json(path)
    comparison = result['comparison']
    verdict = comparison['result']
    flags = profiles.profile_flags(parent, segment) + ([extra] if extra else [])
    require(result['real'] and result['flags'] == flags and result['source_sha256'] == sha256((ROOT / source).read_bytes())
            and result['object_sha256'] == identity(path.parent / 'OUTPUT.OBJ')['sha256'], 'control identity mismatch')
    print(parent, label, verdict, result['code_bytes'], result['object_sha256'], file=sys.stderr, flush=True)
    if negative and not (allow_neutral and verdict in profiles.GOOD):
        rejected = verdict == 'RULED_OUT_MEMBER'
        if allow_neutral and verdict == 'NO_COMPLETE_MATCH':
            result['control_object_hex'] = (path.parent / 'OUTPUT.OBJ').read_bytes().hex()
            rejected = profiles.refuted_unit_control(
                dict(result=verdict, control_object_hex=result['control_object_hex'],
                     dosbox_sha256=result['object_sha256'], c2_emu_sha256=result['object_sha256']),
                segment, [row['name'] for row in result['rows']], replay_code=replay_code)
        require(run.returncode == 1 and rejected,
                'negative control needs a proved contradiction, got ' + verdict)
    else:
        require(run.returncode == 0 and verdict in profiles.GOOD and not comparison['issues']
                and not comparison.get('scaffold_segments') and not comparison.get('helper_stand_in_calls'),
                'incomplete whole unit: ' + verdict + ' ' + str(comparison['issues'][:3]))
    return result


def record_trial(folder, comp, parent, extra, previous=None, profile='unit'):
    source = relative(folder / 'source.c')
    if previous:
        segment = comp.get('logical_group', comp['segment'])
        winner = profile
        trials = {name: control(source, segment, name, None, negative=True, allow_neutral=True, replay_code=winner=='unit-zi')
                  for name in dict.fromkeys([*previous.values(), *(['unit'] if winner == 'unit-zi' else [])])}
        trials[winner] = control(source, segment, winner, None)
    else:
        winner = extra or 'profile'
        trials = {'profile': control(source, comp['segment'], parent, None, negative=bool(extra))}
        if extra:
            trials[extra] = control(source, comp['segment'], parent, extra)
    settings = {}
    functions = [dict(symbol=name, settings={}) for name in comp['publics']]
    for label, result in trials.items():
        comparison = result['comparison']
        names = [row['name'] for row in result['rows']]
        require(names == comp['publics'], 'component public order/scope differs, missing %s, extra %s' %
                (sorted(set(comp['publics']) - set(names)), sorted(set(names) - set(comp['publics']))))
        # unit_check --real previously required byte equality of the two objects.
        digest = result['object_sha256']
        good = comparison['result'] in profiles.GOOD
        outcome = 'winner' if label == winner else ('neutral' if good else 'rejected')
        settings[label] = dict(flags=result['flags'], dosbox_sha256=digest, c2_emu_sha256=digest,
                               outcome=outcome, logs=result['logs'],
                               code_bytes=result['code_bytes'], object_fixups=result['object_fixups'],
                               contributions=[{k: c[k] for k in ('segment', 'original_segment', 'original_offset',
                                               'length', 'literal_equal', 'literal_compared')}
                                              for c in comparison.get('contributions', [])],
                               **{k: comparison.get(k) for k in ('result', 'issues', 'literal_equal',
                                  'literal_compared', 'fixups_equal', 'fixups_total', 'placements')})
        if 'codeview' in result:
            settings[label]['codeview'] = result['codeview']
        if 'control_object_hex' in result:
            settings[label]['control_object_hex'] = result['control_object_hex']
        if comparison.get('private_far_evidence'):
            settings[label]['private_far_evidence'] = comparison['private_far_evidence']
        for function, row in zip(functions, result['rows']):
            exact = (comparison['result'] in profiles.GOOD and 'error' not in row
                     and row['target'] is not None and row['delta'] == 0 and not row['changed'])
            require(exact or not good, 'unverified public ' + row['name'])
            function['settings'][label] = dict(row, exact=exact)
    record = dict(component=comp['id'], parent=parent, source_sha256=identity(ROOT / source)['sha256'],
                  exe_sha256=sha256(fixture('SIMANTW.EXE')), sym_sha256=sha256(fixture('SIMANTW.SYM')),
                  toolchain_lock_sha256=identity(ROOT / 'layout/toolchain.json')['sha256'],
                  functions=functions, settings=settings)
    if previous:
        record['previous_profiles'] = previous
    write_json(folder / 'RESULTS.json', record)
    return trials[winner]


def previous_profiles(cat, comp, profile='unit', *, historical=False):
    previous = {}
    for symbol in comp['publics']:
        resolved = profiles.resolve(symbol, cat, historical=historical)
        key, name = resolved['component'], resolved['name']
        require(key in comp['components'] and previous.setdefault(key, name) == name,
                'component or profile ambiguity for ' + symbol)
    require(profile not in previous.values() and 'unit-zi' not in previous.values(), 'unit profile already assigned in this scope')
    return previous


def assign_unit(cat, comp, previous, evidence, reason, profile='unit'):
    """Keep earlier context definitions. Supersede only assignments wholly inside the new scope."""
    cid = comp['id']
    members = set(comp['publics'])
    old = []
    for a in cat['assignments']:
        scope = set(cat['contexts'].get(a.get('context'), {}).get('publics', [])) | set(a.get('symbols', []))
        if scope & members:
            require(scope <= members, 'cannot partially supersede ' + a['id'])
            old.append(a)
    context = cat['contexts'].setdefault(cid, dict(publics=comp['publics'], segment=comp['segment'],
        source='evidence/topology/build-topology.json', basis='Strict whole-unit comparison', recorded=publication.timestamp()))
    require(context['publics'] == comp['publics'] and context['segment'] == comp['segment'],
            'catalogue context differs from topology for ' + cid)
    context['components'] = comp['components']
    assignment = dict(id='asg-' + cid.replace(':', '-').lower() + '-' + profile, context=cid, profile=profile,
                      symbols=[], strength='STRICT', evidence=evidence, reason=reason,
                      previous_profiles=previous, reviewed=publication.timestamp())
    if 'logical_group' in comp:
        assignment['logical_group'] = comp['logical_group']
    if old:
        assignment['supersedes'] = old[0]['id'] if len(old) == 1 else [a['id'] for a in old]
    cat['assignments'] = [a for a in cat['assignments'] if a not in old] + [assignment]


def register(comp, source, reason):
    if len(comp.get('components', [])) <= 1:
        return tu_assembly.build_unit(comp['id'], unit_source=source, reason=reason, fresh_review=True)
    # The reviewed-source composer accepts one component. Give it the exact,
    # MAPSYM-checked union as a private input, leaving the proof topology intact.
    original = tu_assembly.TOPOLOGY
    projection = ROOT / 'build/reviewed-scope.json'
    joined = dict(comp, join_evidence=dict(components=comp['components'], trial=relative((ROOT / source).with_name('RESULTS.json'))))
    write_json(projection, dict(units=[dict(segment=comp['segment'], candidate_unit=comp['id'], components=[joined])]))
    try:
        tu_assembly.TOPOLOGY = projection
        return tu_assembly.build_unit(comp['id'], unit_source=source, reason=reason, fresh_review=True)
    finally:
        tu_assembly.TOPOLOGY = original


def assign(cat, comp, parent, extra, evidence, reason):
    """Replace only the exact component assignment, preserving every other scope."""
    cid = comp['id']
    context = cat['contexts'].setdefault(cid, dict(publics=comp['publics'], segment=comp['segment'],
        source='evidence/topology/build-topology.json', basis='Whole component', recorded=publication.timestamp()))
    require(context['publics'] == comp['publics'] and context['segment'] == comp['segment'],
            'catalogue context differs from topology for ' + cid)
    name = parent + '-' + extra[1:].lower()
    profile = cat['profiles'].setdefault(name, dict(flags=cat['profiles'][parent]['flags'],
        parents=[parent], inline_level=int(extra[-1]), description=parent + ' with ' + extra + ' for proven whole units.'))
    require(profile.get('parents') == [parent] and profiles.profile_flags(name, comp['segment'], cat)
            == profiles.profile_flags(parent, comp['segment'], cat) + [extra], 'incompatible inline profile ' + name)
    assignment = dict(id='asg-' + cid.replace(':', '-').lower() + '-' + name, context=cid, profile=name,
                      symbols=[], strength='STRICT', evidence=evidence, reason=reason, reviewed=publication.timestamp())
    old = [a for a in cat['assignments'] if a.get('context') == cid]
    require(len(old) <= 1, 'multiple assignments for ' + cid)
    if old:
        require(not old[0].get('symbols') and old[0]['profile'] == parent, 'cannot supersede a broader assignment')
        assignment['supersedes'] = old[0]['id']
        cat['assignments'][cat['assignments'].index(old[0])] = assignment
    else:
        cat['assignments'].append(assignment)
    return name


def prior_recipes(current, publics):
    old = {n: current[n] for n in publics if n in current}
    sources = {r['source'] for r in old.values()}
    rest = sorted(n for n, r in current.items() if r['source'] in sources and n not in old)
    require(not rest, 'partial supersession, also owned by old sources: ' + ', '.join(rest))
    return old


def check_ranges(prior, candidate, exe, before, after):
    for state, report in [('before', before), ('after', after)]:
        require(report['status'] == 'HYBRID_EXACT', state + ' image failed: ' + str(report['problems'][:4]))
    for key, value in prior.items():
        require(candidate.get(key) == value, 'lost or changed initialized byte or chain role at %04X:%04X' % key)

    def raw(report):
        return {i for rows in report['intervals'].values() for r in rows for i in range(r['start'], r['end'])}

    unowned = raw(before)
    added = raw(after) - unowned
    if added:
        raise FormatError('new raw debt at file offset %X (%d bytes)' % (min(added), len(added)))
    for seg, off in sorted(candidate.keys() - prior.keys()):
        if not candidate[seg, off][1]:
            require(exe['segments'][seg-1]['file_offset'] + off in unowned,
                    'new overlap at %04X:%04X' % (seg, off))
    require(after['debt_total'] <= before['debt_total'], 'increased debt')
    require(after['claim_conflicts']['bytes'] <= before['claim_conflicts']['bytes'], 'more claim conflicts')


def totals(targets, report):
    code = [r for r in targets.values() if r.get('kind') != 'DATA']
    return dict(functions=len(code), code_bytes=sum(r['size'] for r in code), owned_c=report['owned']['C'],
                debt=report['debt_total'], conflicts=report['claim_conflicts']['bytes'], image=report['status'])


def retained_zero_owners(claims, retained):
    """Only discard redundant reservations fully covered by retained initialized proofs."""
    owners = {}
    for path, placed in retained:
        for key in claims.keys() & placed.keys():
            require(claims[key] == 0 and placed[key] == (0, False),
                    'retained proof is not an initialized zero at %04X:%04X' % key)
            require(key not in owners, 'ambiguous retained zero at %04X:%04X' % key)
            owners[key] = path
    missing = claims.keys() - owners.keys()
    if missing:
        raise FormatError('private FAR_DATA lacks retained initialized proof at %04X:%04X' % min(missing))
    return {'%04X:%04X' % key: path for key, path in sorted(owners.items())}


def carry_zero_fill(retiring, candidate, initialized, retained):
    """Collapse identical private reservations from retiring fragments only.

    Each claim comes from image.far_bss_claims on an independently verified
    member. Include entire retained contributions, even uninitialized spans
    rejected for credit by the image builder. Never count fill as initialized.
    """
    require(candidate and retiring and not any(candidate.values())
            and all(old == candidate for old in retiring.values()),
            'new or changed private FAR_DATA requires separate ownership review')
    require(candidate.keys().isdisjoint(initialized), 'private zero-fill overlaps initialized bytes')
    for path, parts in retained:
        for part in parts:
            start = part['original_offset']
            for key in candidate:
                if key[0] == part['original_segment'] and start <= key[1] < start + part['length']:
                    raise FormatError('private zero-fill overlaps retained %s at %04X:%04X' % (path, *key))
    return {'%04X:%04X' % key: sorted(retiring) for key in sorted(candidate)}


def proof_scope(spec, proof, winner, current):
    old = prior_recipes(current, spec['members'])
    receipt = proof['receipt']
    require(proof['admitted'] and proof['verify_only'] and proof['unit'] == spec['unit']
            and proof['source_identity'] == spec['source_identity'] and receipt['flags'] == winner['flags']
            and receipt['object_identity']['sha256'] == winner['object_sha256']
            and proof['publics'] == sorted(spec['members']) == sorted(proof['targets'])
            and proof['superseded_recipes'] == old, 'verification scope, source, object or supersession drift')
    return old


def preflight(spec, proof, winner, manifest, migration=None):
    current = recipes()
    old = proof_scope(spec, proof, winner, current)
    receipt = proof['receipt']
    rows = manifest['game_objects']
    removed = [r for r in rows if r['symbol'] in old]
    kept = [r for r in rows if r['symbol'] not in old]
    require(sorted(r['symbol'] for r in removed) == sorted(old), 'manifest drift')
    require(not {r['object'] for r in removed}.intersection(r['object'] for r in kept), 'partial object replacement')
    raw = fixture('SIMANTW.EXE')
    exe = ne.parse(raw)
    symbols = mapsym.parse(fixture('SIMANTW.SYM'))
    imports = library_match.import_symbols(ROOT / 'toolchain/sdk300/WLIB/LIBW.LIB')
    scaffolds = image.scaffold_ranges(manifest)

    def regenerate(row):
        path = ROOT / row['object']
        require(identity(path) == row['identity'], 'object drift ' + str(path))
        module = (sdk_runtime.parse if 'member_sha256' in row else omf.parse)(path.read_bytes())
        comparison, placed = image.regenerate(module, raw, exe, symbols, imports)
        return module, comparison, placed

    retained, retiring, incoming = {}, {}, {}
    def positions(row, previous=False):
        module, comparison, placed = regenerate(row)
        claims = image.far_bss_claims(module, comparison, raw, exe, symbols)
        if claims:
            if previous:
                retiring[row['object']] = claims
            else:
                incoming.update(claims)
        gaps = scaffolds.get(row['object'], ())
        return {k: v for k, v in placed.items() if k[0] != 10 or not any(a <= k[1] < b for a, b in gaps)}

    prior = {}
    objects = {row['identity']['sha256']: row for row in removed}
    for row in objects.values():
        for key, value in positions(row, previous=True).items():
            require(prior.setdefault(key, value) == value, 'prior owners disagree at %04X:%04X' % key)
    new = dict(object=receipt['object'], identity=receipt['object_identity'], receipt=receipt)
    candidate = positions(new)
    if migration is not None:
        require(candidate == prior, 'migration changed initialized positions, values or loader roles')
    carried = {}
    if incoming:
        distinct = {r['identity']['sha256']: r for r in kept + manifest['runtime_objects']}
        carried = carry_zero_fill(retiring, incoming, prior.keys() | candidate.keys(),
                                  ((r['object'], regenerate(r)[1]['contributions']) for r in distinct.values()))
    elif retiring:
        # A dropped reservation needs an independent initialized owner.
        distinct = {r['identity']['sha256']: r for r in kept}
        for path, claims in retiring.items():
            retained[path] = retained_zero_owners(
                claims, ((r['object'], regenerate(r)[2]) for r in distinct.values()))
    # image.build excludes loader chains from object ownership. Check even
    # those new selector slots against retained objects' initialized ranges.
    chains = {k for k in candidate.keys() - prior.keys() if candidate[k][1]}
    if chains:
        for row in {r['identity']['sha256']: r for r in kept + manifest['runtime_objects']}.values():
            module = (sdk_runtime.parse if 'member_sha256' in row else omf.parse)((ROOT / row['object']).read_bytes())
            _, placed = image.regenerate(module, raw, exe, symbols, imports)
            shared = chains.intersection(placed)
            if shared:
                raise FormatError('new loader-site overlap at %04X:%04X with %s' % (*min(shared), row['object']))
    # Use the same receipt-bound projection for scaffold masks and image.
    from unit_transaction import projected, trial
    staged, replacement = projected(migration if migration is not None else read_json(ROOT / 'src/recovery.json'), manifest, [trial(proof)])
    require(not image.scaffold_ranges(replacement, staged).get(new['object']),
            'candidate contains masked scaffold data')
    before = image.build(write=False, debt=True, manifest=manifest)
    after = image.build(write=False, debt=True, manifest=replacement, recovery=staged)
    check_ranges(prior, candidate, exe, before, after)
    return dict(before=totals(current, before), after=totals({**current, **proof['targets']}, after),
                replaced=len(old), old_objects=len(objects), initialized=[len(prior), len(candidate)],
                retained_zero_owners=retained, carried_zero_fill=carried)


def promote(args, unit, verify_only):
    command = [sys.executable, '-B', 'tools/promote.py', '--unit', unit, '--reason', args.reason]
    if args.steered:
        command += ['--steered', args.steered]
    if verify_only:
        command.append('--verify-only')
    run = subprocess.run(command, cwd=ROOT, stdout=subprocess.PIPE, text=True, check=True)
    return json.loads(run.stdout)


def prepare(args):
    from verify_recovery import verify
    comp = (profiles.unit_context(args.component, args.through) if args.profile
            else tu_assembly.topology_units()[args.component])
    cid = comp['id']
    cat = profiles.catalog()
    profiles.validate(cat)
    folder = ROOT / args.folder
    evidence = [relative(folder / f) for f in ('RESULTS.json', 'REPORT.md', 'source.c')]
    if args.profile:
        name = args.profile
        if getattr(args, 'nt', None):
            comp['logical_group'] = args.nt
        # A joined replacement re-tests the pre-batch assignments. Its
        # exact fragment receipts remain in superseded_recipes.
        previous = previous_profiles(cat, comp, name, historical=getattr(args, 'finish_save', False))
        winner = record_trial(folder, comp, None, None, previous, name)
        assign_unit(cat, comp, previous, evidence, args.reason, name)
        write_json(profiles.CATALOG, cat)
    else:
        resolutions = [profiles.resolve(n, cat) for n in comp['publics']]
        current = resolutions[0]['name']
        require(all(p['component'] == cid and p['name'] == current for p in resolutions),
                'component or profile ambiguity for ' + cid)
        require(current not in ('unit','unit-zi'), 'unit profile already assigned in this scope')
        parent, extra = current, args.extra
        if 'inline_level' in cat['profiles'][current]:
            parent, = cat['profiles'][current]['parents']
            inline = '/Ob%d' % cat['profiles'][current]['inline_level']
            require(extra in (None, inline), 'conflicting assigned inline level')
            extra = inline
        winner = record_trial(folder, comp, parent, extra)
        name = current
        if extra and current == parent:
            name = assign(cat, comp, parent, extra, evidence, args.reason)
            write_json(profiles.CATALOG, cat)
    profiles.validate()
    require(all(profiles.resolve(n, cat)['name'] == name for n in comp['publics']), 'assignment did not cover component')
    spec = register(comp, relative(folder / 'source.c'), args.reason)
    require(spec['members'] == comp['publics'], 'registered scope differs from comparison')
    unit = spec['unit']
    require(spec['flags'] == winner['flags'], 'unit flags differ from trial')
    test = tu_assembly.test_unit(unit)
    require(test['result'] in profiles.GOOD, 'unit test failed: ' + str(test))
    print('Verifying protected manifest and fresh unit', unit, file=sys.stderr, flush=True)
    manifest = read_json(ROOT / MANIFEST)
    verify(manifest, recipes(), publish=False)
    checked = promote(args, unit, True)
    require(checked['admission'] == 'PASSED', 'verify-only failed')
    print('Verify-only passed. Checking initialized positions and both images.', file=sys.stderr, flush=True)
    proof = read_json(ROOT / checked['evidence'])
    result = {}
    if args.profile:
        settings = read_json(folder / 'RESULTS.json')['settings']
        result['controls'] = {k: v['outcome'] for k, v in settings.items() if k != name}
        result['diagnostics'] = winner['logs']['c2_emu'].strip()
    result.update(component=cid, unit=unit, id=checked['id'], profile=name, publics=len(comp['publics']),
                  result=checked['result'], object_sha256=winner['object_sha256'], published=False)
    return spec, proof, winner, manifest, result


def validate_stage(result):
    if result.get('finish_save'):
        import save_completion
        save_completion.complete(result)
    validation = subprocess.run([sys.executable, '-B', 'tools/validate.py'], cwd=ROOT)
    if validation.returncode:
        log = ROOT / 'build/validation/tests.log'
        raise FormatError('validation failed. ' + (log.read_text(encoding='utf-8')[-3000:] if log.exists() else ''))
    require(totals(recipes(), read_json(ROOT / 'docs/image.json')) == result['after'],
            'validation totals differ from preflight')


def validate_projection(result, staged, manifest, verified):
    """Expose the verify-only receipts to the same full gate, in the disposable tree only."""
    require((ROOT / 'build/request.json').is_file() and Path(os.environ.get('TMP', '')).resolve() == ROOT
            and os.environ.get('TMP'), 'projection requires an isolated integration stage')
    progress = {k: v for k, v in verified.items() if k not in ('game', 'runtime')}
    from verification_report import pack_report
    for name, value in zip(publication.CORE, (staged, manifest, pack_report(verified), progress), strict=True):
        write_json(ROOT / name, value)
    validate_stage(result)


def rebind(ledger, old_digest, new_digest):
    """Retain the exact old donor/range decisions. image.build proves them again."""
    records = ledger.get('unit_transfers', [])
    require(old_digest != new_digest and not any(
        old_digest == r['donor'] or new_digest in (r['donor'], r['receiver']) for r in records),
        'unexpected migration ownership')
    changed = [dict(r, receiver=new_digest) if r['receiver']==old_digest else r for r in records]
    return dict(ledger, unit_transfers=changed), [r for r in changed if r['receiver']==new_digest]


def migrate(args, prepared):
    """Exchange exactly one complete, previously admitted object in the private stage."""
    import unit_transaction as tx
    spec, proof, winner, manifest, member = prepared
    ledger = read_json(ROOT / 'src/recovery.json')
    old = proof_scope(spec, proof, winner, ledger['targets'])
    require(args.profile == 'unit-zi' and set(old) == set(spec['members'])
            and all(t.get('unit') and not t.get('scaffold') and t['comparison']=='member'
                    and t.get('profile') in ('unit', 'og-ob2') for t in old.values()),
            'migration requires an entire admitted whole unit')
    previous = {t['unit'] for t in old.values()}
    require(len(previous)==1 and len({t['source'] for t in old.values()})==1
            and {n for n,t in ledger['targets'].items() if t.get('unit') in previous} == set(old),
            'migration crosses a previous unit boundary')
    rows = [r for r in manifest['game_objects'] if r['symbol'] in old]
    digests = {r['identity']['sha256'] for r in rows}
    require(len(digests)==1, 'migration must retire exactly one object')
    digest, = digests
    require(all((r['symbol'] in old) == (r['identity']['sha256']==digest)
                for r in manifest['game_objects']), 'incomplete migration scope')
    require(all((t['segment'], t['offset'], t['size']) ==
                tuple(proof['targets'][n][k] for k in ('segment','offset','size'))
                for n,t in old.items()), 'migration changes public extent')
    updated, rebound = rebind(ledger, digest, member['object_sha256'])
    stats = preflight(spec, proof, winner, manifest, updated)
    require(stats['before'] == stats['after'], 'migration changed coverage totals')
    audit = dict(previous_unit=next(iter(previous)), previous_object=digest, transfers=rebound,
                 members=[proof['id']], initialized=stats['initialized'], new_object=member['object_sha256'])
    result = dict(stats, deliveries=[member], audit=audit, published=False)
    if args.publish:
        tx.finish([args], [prepared], updated, manifest, result)
    else:
        staged, replacement = tx.projected(updated, manifest, [tx.trial(proof)])
        verified = tx.verify(replacement, staged['targets'], publish=False)
        validate_projection(result, staged, replacement, verified)
    return result


def stage():
    """Only run inside the disposable copy."""
    requests = [argparse.Namespace(**item) for item in read_json(ROOT / 'build/request.json')]
    prepared = [prepare(args) for args in requests]
    args = requests[0]
    if getattr(args, 'migrate', False):
        require(len(requests)==1, 'one migration at a time')
        write_json(ROOT / 'build/result.json', migrate(args, prepared[0]))
        return
    if args.with_data or args.supersede is not None or len(requests) > 1:
        import unit_transaction
        result = unit_transaction.review(requests, prepared)
        write_json(ROOT / 'build/result.json', result)
        return
    spec, proof, winner, manifest, result = prepared[0]
    result.update(preflight(spec, proof, winner, manifest))
    unit = result['unit']
    if args.publish:
        promoted = promote(args, unit, False)
        require(promoted['status'] == 'PROMOTED' and promoted['id'] == proof['id']
                and promoted['symbols'] == proof['publics'], 'publication scope changed')
        actual = read_json(ROOT / promoted['evidence'])
        require(actual['receipt']['object_identity'] == proof['receipt']['object_identity']
                and actual['superseded_recipes'] == proof['superseded_recipes'], 'published object or prior rows changed')
        validate_stage(result)
        result.update(provenance=promoted['provenance'], receipt_object=actual['receipt']['object'])
    else:
        import unit_transaction as tx
        staged, replacement = tx.projected(read_json(ROOT / 'src/recovery.json'), manifest, [tx.trial(proof)])
        verified = tx.verify(replacement, staged['targets'], publish=False)
        validate_projection(result, staged, replacement, verified)
    write_json(ROOT / 'build/result.json', result)


def install(dest, files, label):
    """Install side files and commit the gate's four core values last, under publication_lock."""
    values = {name: read_json(dest / name) for name in publication.CORE}
    old = {}
    created = set()
    try:
        for name in files:
            path = ROOT / name
            require(path.resolve().is_relative_to(ROOT) and (dest / name).resolve().is_relative_to(dest),
                    'unsafe installation path ' + name)
            for parent in path.parents:
                if parent.exists():
                    break
                created.add(parent)
            old[path] = path.read_bytes() if path.exists() else None
            publication.atomic_bytes(path, (dest / name).read_bytes())
        # Also cover errors finalizing the journal after the core writes.
        for path in [publication.JOURNAL] + [ROOT / name for name in publication.CORE]:
            old[path] = path.read_bytes() if path.exists() else None
        publication.commit(values, label)
    except BaseException:
        for path, data in reversed(old.items()):
            if data is None:
                path.unlink(missing_ok=True)
            elif not path.exists() or path.read_bytes() != data:
                publication.atomic_bytes(path, data)
            path.with_name(path.name + '.publication-tmp').unlink(missing_ok=True)
        for directory in sorted(created, key=lambda d: len(d.parts), reverse=True):
            if directory.is_dir() and not any(directory.iterdir()):
                directory.rmdir()
        raise


def baseline():
    paths = [CATALOG, MANIFEST, PROVENANCE, 'src/recovery.json', 'evidence/topology/build-topology.json',
             'layout/toolchain.json', 'layout/fixtures.json']
    return {p: identity(ROOT / p) if (ROOT / p).exists() else None for p in paths}


def delivery(args):
    if args.publish:
        require(os.environ.get('SIMANTW_WORKER') == 'supervisor', 'set SIMANTW_WORKER=supervisor to publish')
    cid = args.component
    require(cid in tu_assembly.topology_units() and re.fullmatch(r'[A-Za-z0-9_]+:[0-9A-Fa-f]{4}', cid),
            'unknown or unsafe component ' + cid)
    require(not args.through or args.profile in ('unit','unit-zi'), '--through requires --profile unit')
    scope = profiles.unit_context(cid, args.through) if args.profile else dict(id=cid, components=[cid])
    if getattr(args, 'nt', None):
        require(args.profile == 'unit-zi' and any((v[0], v[3]) == (scope['id'], args.nt)
                for v in profiles.PACKED_ZI.values()), 'unreviewed /NT group')
    require(args.reason.strip() and (args.steered is None or args.steered.strip()), 'empty reason or steering text')
    source = (ROOT / args.source).resolve(strict=True)
    report = ((ROOT / args.evidence_from if args.evidence_from else source.parent) / 'REPORT.md').resolve(strict=True)
    require(source.is_relative_to(ROOT) and source.suffix.lower() == '.c' and report.is_relative_to(ROOT)
            and report.read_bytes().strip(), 'need a repository C source and nonempty worker REPORT.md')
    folder = 'evidence/experiments/units/' + scope['id'].replace(':', '_')
    if args.profile == 'unit-zi':
        folder += '_zi'
        if any(recipes().get(n, {}).get('unit') for n in scope['publics']):
            require(getattr(args, 'migrate', False) or getattr(args, 'finish_save', False), 'use --migrate to replace a landed unit')
    return scope, source, report, folder


def integrate(args):
    finish = getattr(args, 'finish_save', False)
    if finish:
        import save_completion
        predecessor = save_completion.check_request(args)
    if getattr(args, 'migrate', False):
        require(args.profile == 'unit-zi' and not args.also and not args.with_data and args.supersede is None,
                '--migrate requires one unit-zi source without other replacements')
    requests = [args]
    data = None
    if args.with_data:
        data = (ROOT / args.with_data).resolve(strict=True)
        require(not args.also and data.is_relative_to(ROOT) and data.suffix.lower() == '.c',
                '--with-data requires one unit and one repository C file')
    if args.with_data or args.also or args.supersede is not None:
        require(args.profile == 'unit' or finish, 'group and ownership options require --profile unit')
    for item in args.also:
        cid, sep, path = item.partition('=')
        require(sep and path, 'expected --also COMPONENT=SOURCE')
        requests.append(argparse.Namespace(**{**vars(args), 'source': path, 'component': cid,
                                             'through': None, 'evidence_from': None}))
    inputs = [delivery(r) for r in requests]
    components = [cid for scope, *_ in inputs for cid in scope['components']]
    require(len(set(components)) == len(components), 'overlapping transaction components')
    WORK.mkdir(parents=True, exist_ok=True)
    with publication.publication_lock() if args.publish else nullcontext():
        for component in components:
            unit_owner.require(component, 'supervisor')
        require(not publication.JOURNAL.exists() or read_json(publication.JOURNAL)['status'] != 'PREPARED',
                'pending publication, recover it first')
        for _, _, _, folder in inputs:
            require(not (ROOT / folder).exists(), 'unit evidence already exists: ' + folder)
        original = baseline()
        # Full validation invokes MSC 6 as well as MSC 7. The former cannot
        # open intermediates with a deeply nested absolute DOS TMP path.
        with intake_scratch.stage_directory() as tmp:
            dest = Path(tmp)
            print('Preparing isolated snapshot for', components, file=sys.stderr, flush=True)
            snapshot(dest, True)
            batch = []
            for request, (_, source, report, folder) in zip(requests, inputs):
                (dest / folder).mkdir(parents=True)
                shutil.copyfile(source, dest / folder / 'source.c')
                shutil.copyfile(report, dest / folder / 'REPORT.md')
                batch.append(dict(vars(request), folder=folder))
            if data:
                shutil.copyfile(data, dest / 'build/companion.c')
            write_json(dest / 'build/request.json', batch)
            env = dict(os.environ, SIMANT_COMPILER_REFERENCE='1', PYTHONDONTWRITEBYTECODE='1',
                       TEMP=tmp, TMP=tmp, TMPDIR=tmp)
            subprocess.run([sys.executable, '-B', '-c', "import sys; sys.path.insert(0,'tools'); import integrate; integrate.stage()"],
                           env=env, cwd=dest, stdout=sys.stderr, check=True)
            result = read_json(dest / 'build/result.json')
            require(original == baseline(), 'canonical inputs changed during integration, retry from a fresh snapshot')
            if finish:
                require(result.get('finish_save') and predecessor == save_completion.inputs(),
                        'whole inputs changed during integration')
            members = result.get('deliveries', [result])
            require(len(members) == len(inputs), 'transaction size changed')
            new = []
            for (scope, source, report, folder), member in zip(inputs, members):
                require(member['component'] == scope['id'], 'reviewed scope changed')
                unit = 'evidence/recovery/units/' + member['unit']
                ident = member['id']
                paths = ['src/recovered/' + ident + '.c', 'evidence/recovery/promotions/' + ident + '.json',
                         'build/recovered/' + ident + '.obj']
                for name in [unit] + paths:
                    require(not (ROOT / name).exists(), 'would overwrite existing unit artifact ' + name)
                require(source.read_bytes() == (dest / folder / 'source.c').read_bytes()
                        and report.read_bytes() == (dest / folder / 'REPORT.md').read_bytes(), 'worker delivery changed')
                if args.publish:
                    new.extend(paths)
                    require(member['receipt_object'] == paths[2], 'non-durable receipt object')
                    for tree in (folder, unit):
                        new.extend(p.relative_to(dest).as_posix() for p in (dest / tree).rglob('*') if p.is_file())
            if data:
                require(data.read_bytes() == (dest / 'build/companion.c').read_bytes(), 'data source changed')
                companion = result['companion']
                key = companion['id']
                require(key == 'data_companion-' + identity(data)['sha256'][:10], 'data identity drift')
                paths = ['src/recovered/' + key + '.c', 'evidence/recovery/promotions/' + key + '.json',
                         'build/recovered/' + key + '.obj']
                require(not any((ROOT / path).exists() for path in paths), 'data path collision')
                if args.publish:
                    require(companion['receipt_object'] == paths[2], 'non-durable data receipt')
                    new.extend(paths)
            if args.publish:
                if finish:
                    new.extend(save_completion.FILES)
                require(len(set(new)) == len(new), 'transaction path collision')
                with unit_owner._lock():
                    for component in components:
                        unit_owner.require(component, 'supervisor')
                    install(dest, new + [CATALOG, PROVENANCE, 'docs/image.json', 'build/image/ledger.json',
                                         'build/image/SIMANTW.EXE'], ident)
                result['published'] = True
            return result


def main():
    if sys.argv[1:] == ['--clean']:
        print(json.dumps(intake_scratch.clean(), indent=2))
        return
    parser = argparse.ArgumentParser(description=__doc__, allow_abbrev=False)
    parser.add_argument('source')
    parser.add_argument('--component', required=True)
    parser.add_argument('--through', help='last complete component of a contiguous --profile unit delivery')
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--extra', choices=['/Ob2'])
    mode.add_argument('--profile', choices=['unit', 'unit-zi'])
    parser.add_argument('--migrate', action='store_true', help='replace one complete admitted unit and reprove all ownership transfers')
    parser.add_argument('--nt', help='reviewed logical /NT group for a pinned packed unit')
    parser.add_argument('--reason', required=True)
    parser.add_argument('--finish-save', action='store_true',
                        help='replace the reviewed M87 fragments, use the tracked disclosure and reprove LINK + RC')
    parser.add_argument('--steered')
    parser.add_argument('--evidence-from', help='directory containing REPORT.md (defaults to source directory)')
    parser.add_argument('--also', action='append', default=[], metavar='COMPONENT=SOURCE',
                        help='another complete component in the same transaction, sharing reason and steering')
    parser.add_argument('--supersede', help='comma-separated exact source stems to audit and transfer')
    parser.add_argument('--with-data', metavar='FILE.c', help='prove a new companion data module in the same transaction')
    parser.add_argument('--publish', action='store_true', help='requires SIMANTW_WORKER=supervisor')
    print(json.dumps(integrate(parser.parse_args()), indent=2))


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as exc:
        raise SystemExit('ERROR: ' + str(exc))
