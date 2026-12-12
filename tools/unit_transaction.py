"""Audit one or more full units as a single replacement in integrate's private copy."""
from pathlib import Path
import sdk_runtime
import json
import os

from common import ROOT, FormatError, fixture, identity, read_json, write_json
import image
import integrate as intake
import library_match
import mapsym
import ne
import omf
import ownership_transfer as transfer
import publication
from verify_recovery import verify

require = transfer.require


def requested(value):
    names = value.split(',') if value is not None else []
    require(len(names) == len(set(names)) and all(x.strip() == x and x for x in names),
            'duplicate or empty supersession ID')
    return set(names)


def merge(result, positions):
    shared = result.keys() & positions.keys()
    if shared:
        raise FormatError('candidate units overlap at %04X:%04X' % min(shared))
    result.update(positions)


def rejected_reservation(module, comparison, exe, raw, initialized):
    """Retiring an invalid BSS suggestion never creates credit.

    Require each byte to have an independent, initialized non-chain owner.
    Restrict this case to an entire uninitialized named far contribution.
    """
    holes = {}
    for part in comparison['contributions']:
        source = module['segments'][part['segment_index'] - 1]
        if source['class'] != 'FAR_DATA' or source['name'] not in ('PACK', 'SIMANT_DATA_GROUP'):
            continue
        if source['initialized_ranges'] == [[0, source['length']]]:
            continue
        require(not source['initialized_ranges'], 'partial far reservation needs independent review')
        sg, start = part['original_segment'], part['original_offset']
        seg = exe['segments'][sg - 1]
        require(seg['kind'] == 'DATA' and 0 <= start < start + part['length'] <= seg['logical_size'],
                'invalid retiring reservation bounds')
        for pos in range(start, start + part['length']):
            value = raw[seg['file_offset'] + pos]
            require(initialized.get((sg, pos)) == (value, False),
                    'no initialized witness for retiring reservation at %04X:%04X' % (sg, pos))
            holes[sg, pos] = value
    require(holes, 'missing reservation')
    return dict(ranges=transfer.ranges(holes), values=bytes(holes[k] for k in sorted(holes)).hex())


def trial(proof):
    receipt = proof['receipt']
    row = dict(object=receipt['object'], identity=receipt['object_identity'], receipt=receipt)
    return proof, [dict(row, symbol=name) for name in proof['publics']]


def projected(ledger, manifest, collected):
    """Use the verified receipt for each new public, leaving other rows intact."""
    targets = dict(ledger['targets'])
    rows = {r['symbol']: r for r in manifest['game_objects']}
    for proof, entries in collected:
        receipt = proof['receipt']
        require({e['symbol'] for e in entries} == set(proof['targets']), 'projected public drift')
        for entry in entries:
            name = entry['symbol']
            rows[name] = entry
            targets[name] = dict(proof['targets'][name], source=receipt['source'], compiler=receipt['compiler'],
                                 flags=receipt['flags'], profile=proof.get('compiler_profile', {}).get('name', 'unit'),
                                 unit=proof['unit'])
    return dict(ledger, targets=targets), dict(manifest, game_objects=list(rows.values()))


def companion(path, reason, current):
    """Only new initialized data. The ordinary data gate decides its entire scope."""
    import promote
    checked = promote.promote_data(path, reason, verify_only=True)
    require(checked['admission'] == 'PASSED', 'data gate failed')
    proof = read_json(ROOT / checked['evidence'])
    require(proof['verify_only'] and proof['source_identity'] == identity(path)
            and not proof['superseded_recipes'] and not current.keys() & proof['targets'].keys()
            and proof['targets'] and all(t['comparison'] == 'data_member' for t in proof['targets'].values()),
            'companion must prove a new initialized data module')
    return proof


def review(requests, prepared):
    args = requests[0]
    ledger = read_json(ROOT / 'src/recovery.json')
    current = ledger['targets']
    manifest = prepared[0][3]
    permitted = requested(args.supersede)
    used, old, candidates = set(), {}, {}
    raw = fixture('SIMANTW.EXE')
    exe, symbols = ne.parse(raw), mapsym.parse(fixture('SIMANTW.SYM'))
    imports = library_match.import_symbols(ROOT / 'toolchain/sdk300/WLIB/LIBW.LIB')
    scaffold = image.scaffold_ranges(manifest)

    def decode(row):
        path = ROOT / row['object']
        require(identity(path) == row['identity'], 'object drift ' + str(path))
        module = (sdk_runtime.parse if 'member_sha256' in row else omf.parse)(path.read_bytes())
        comparison, placed = image.regenerate(module, raw, exe, symbols, imports)
        gaps = scaffold.get(row['object'], ())
        if gaps:
            placed = {k: v for k, v in placed.items() if k[0] != 10 or not any(a <= k[1] < b for a, b in gaps)}
        return module, comparison, placed

    trials, receivers = [], {}
    for spec, proof, winner, snapshot, result in prepared:
        require(snapshot == manifest, 'protected manifest changed between units')
        prior = intake.proof_scope(spec, proof, winner, current)
        require(not old.keys() & prior.keys(), 'duplicate superseded public')
        old.update(prior)
        _, entries = trial(proof)
        row = entries[0]
        mod, cmp, placed = decode(row)
        require(not image.far_bss_claims(mod, cmp, raw, exe, symbols), 'new private FAR_DATA requires review')
        merge(candidates, placed)
        receivers[row['identity']['sha256']] = (placed, transfer.prefixes(cmp))
        trials.append((proof, entries))
    data_proof = None
    if args.with_data:
        data_proof = companion(ROOT / 'build/companion.c', args.reason, current)
        require(not any(p['targets'].keys() & data_proof['targets'].keys() for p, _ in trials),
                'duplicate data public')
        data_trial = trial(data_proof)
        _, _, placed = decode(data_trial[1][0])
        merge(candidates, placed)
        trials.append(data_trial)
    rows = manifest['game_objects']
    removed = [r for r in rows if r['symbol'] in old]
    kept = [r for r in rows if r['symbol'] not in old]
    require(sorted(r['symbol'] for r in removed) == sorted(old), 'manifest drift')
    retiring = {r['identity']['sha256']: r for r in removed}
    require(not set(retiring).intersection(r['identity']['sha256'] for r in kept), 'partial object replacement')
    prior, retained, records, exceptions = {}, {}, [], []
    for digest, row in {r['identity']['sha256']: r for r in kept + manifest['runtime_objects']}.items():
        _, _, placed = decode(row)
        shared = candidates.keys() & placed.keys()
        if shared:
            recipe = current.get(row.get('symbol'), {})
            source = Path(recipe.get('source', '')).stem
            require(source in permitted and recipe.get('comparison') == 'data_member',
                    'undeclared overlap at %04X:%04X with %s' % (*min(shared), source or row['object']))
            for receiver, (positions, prefix) in receivers.items():
                if positions.keys() & shared:
                    records.append(transfer.transfer(source, digest, receiver, placed, positions, prefix))
            used.add(source)
            for k in shared:
                require(k not in prior, 'duplicate retained owner at %04X:%04X' % k)
                prior[k] = placed[k]
        retained.update(placed)

    correction = set()
    for digest, row in retiring.items():
        mod, comparison, placed = decode(row)
        target = current[row['symbol']]
        source = Path(target['source']).stem
        try:
            claims = image.far_bss_claims(mod, comparison, raw, exe, symbols)
        except FormatError as exc:
            if source not in permitted:
                raise
            witness = rejected_reservation(mod, comparison, exe, raw, {**retained, **candidates})
            exceptions.append(dict(source=source, object=digest, rejected=str(exc), **witness))
            used.add(source)
        else:
            require(not claims, 'retiring zero-fill needs separate review')
        if source in permitted and source == transfer.YELLOW:
            correction = transfer.scaffold_correction(row, target, mod, comparison, exe, symbols)
            require(not correction.intersection(candidates) and not correction.intersection(retained),
                    'corrected gap is not unowned')
            for k in correction:
                require(placed.pop(k) == (0, False), 'expected initialized scaffold zeros')
            used.add(source)
        for k, value in placed.items():
            require(prior.setdefault(k, value) == value, 'inconsistent prior witnesses at %04X:%04X' % k)
    require(used == permitted, 'unused supersession IDs ' + str(sorted(permitted - used)))
    original = image.build(write=False, debt=True, manifest=manifest)
    require(original['status'] == 'HYBRID_EXACT', 'initial image failure')
    before = original
    if correction:
        before = image.build(write=False, debt=True, manifest=manifest, correct_scaffold=True)
        require(before['debt_total'] == original['debt_total'] + len(correction), 'unexpected scaffold correction')
    updated = dict(ledger, unit_transfers=ledger.get('unit_transfers', []) + records)
    staged, replacement = projected(updated, manifest, trials)
    gaps = image.scaffold_ranges(replacement, staged)
    require(not any(gaps.get(r['object']) for _, rows in trials for r in rows), 'candidate would be masked')
    verified = verify(replacement, staged['targets'], publish=False)
    after = image.build(write=False, debt=True, manifest=replacement, recovery=staged)
    intake.check_ranges(prior, candidates, exe, before, after)
    require(after['debt_total'] <= original['debt_total'], 'total raw debt would grow')
    audit = dict(ids=sorted(permitted), transfers=records, rejected_reservations=exceptions,
                 scaffold_only=transfer.ranges(correction), prior_debt=original['debt_total'],
                 corrected_debt=before['debt_total'], after_debt=after['debt_total'],
                 members=[proof['id'] for proof, _ in trials],
                 retired_ranges=transfer.ranges(prior), replacement_ranges=transfer.ranges(candidates))
    result = dict(before=intake.totals(current, original), after=intake.totals(staged['targets'], after),
                  deliveries=[p[4] for p in prepared], published=False, audit=audit)
    if data_proof:
        result['companion'] = dict(id=data_proof['id'], publics=data_proof['publics'],
                                   object_sha256=data_proof['receipt']['object_identity']['sha256'])
    if getattr(args, 'finish_save', False):
        result['finish_save'] = True
    if args.publish:
        finish(requests, prepared, updated, manifest, result, data_proof)
    else:
        intake.validate_projection(result, staged, replacement, verified)
    return result


def finish(requests, prepared, ledger, manifest, result, data_proof=None):
    """Only materialize in the supervisor's isolated copy after the union passed."""
    import promote
    require(os.environ.get('SIMANTW_WORKER') == 'supervisor', 'supervisor required')
    collected = []
    jobs = list(zip(requests, prepared))
    if data_proof:
        jobs.append((requests[0], (None, data_proof, None, None, result['companion'])))
    for args, (spec, checked, winner, _, member) in jobs:
        if spec is None:
            promote.promote_data(ROOT / 'build/companion.c', args.reason, collect=collected)
        else:
            promote.promote_unit(spec['unit'], args.reason, steered=args.steered, collect=collected)
        proof, rows = collected[-1]
        for key in ('id', 'publics', 'source_identity', 'unit', 'superseded_recipes', 'comparison'):
            require(json.loads(json.dumps(proof[key])) == checked[key], 'fresh transaction drift in ' + key)
        require(proof['receipt']['object_identity'] == checked['receipt']['object_identity'],
                'fresh transaction object differs')
        member['receipt_object'] = proof['receipt']['object']
    staged, replacement = projected(ledger, manifest, collected)
    verified = verify(replacement, staged['targets'], publish=False)
    final = image.build(write=False, manifest=replacement, recovery=staged)
    require(intake.totals(staged['targets'], final) == result['after'], 'fresh transaction image drift')
    for (args, job), (proof, rows) in zip(jobs, collected, strict=True):
        proof['ownership_audit'] = result['audit']
        for name in ('unit_transaction', 'ownership_transfer', 'integrate', 'image', 'private_far'):
            path = 'tools/' + name + '.py'
            proof['proof_tools'][path] = identity(ROOT / path)
        proof['image'] = dict(status=final['status'], owned=final['owned'], debt_total=final['debt_total'],
                              claim_conflicts=final['claim_conflicts']['bytes'])
        write_json(ROOT / 'evidence/recovery/promotions' / (proof['id'] + '.json'), proof)
        promote.record_provenance(proof['publics'], proof['id'], args.steered if job[0] is not None else None)
    progress = {k: v for k, v in verified.items() if k not in ('game', 'runtime')}
    with publication.publication_lock():
        publication.commit(dict(zip(publication.CORE, [staged, replacement, verified, progress])),
                           result['audit']['members'][0])
    intake.validate_stage(result)
