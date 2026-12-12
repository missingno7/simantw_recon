"""Fresh LINK 5.30 proof for the complete file regions it can reproduce.

The partial image is structural scaffolding. Only five complete parser-derived
container regions are admitted; segment data and all remaining LINK bytes stay
debt.
"""
import json
import os
import shutil
import subprocess
import tempfile
from pathlib import Path

from common import ROOT, FormatError, fixture, identity, read_json, sha256
import assembler
import compiler
import ne


ORACLE = 'SIMANTW.EXE'
DEF_SOURCE = 'src/link/SIMANTW.DEF'
STRUCTURAL_SOURCES = ('src/link/SEGSTUB.ASM', 'src/link/SHELL.ASM')
# MASM 5.00 emits a bad checksum on the shell's A2 COMENT record.
ASSEMBLER = 'masm510'
LINKER = 'toolchain/msc700/BIN/LINK.EXE'
WINSTUB = 'toolchain/sdk300/WINSTUB/WINSTUB.EXE'
WINSTUB_PIN = {'size': 610,
               'sha256': '7fb9c1c6a87ae28d4db1b7abb8b51a651221986cdb3de59cb3e153c3425e847a'}
CLAIMED_REGION_KINDS = (
    'DOS_HEADER_AND_STUB',
    'RESIDENT_NAMES',
    'NONRESIDENT_NAMES',
    'IMPORTED_NAMES',
    'MODULE_REFERENCES',
)
LINK_ADMISSION_ROOT = ROOT / 'build/link/admissions'
SCOPE = 'LINK 5.30 complete regions only; no segment, NE header/table field, relocation, chain, resource, or padding credit'


def _repo_file(value, label):
    path = Path(value)
    if not path.is_absolute():
        path = ROOT / path
    path = path.resolve()
    try:
        path.relative_to(ROOT.resolve())
    except ValueError as exc:
        raise FormatError(label + ' must stay inside the repository') from exc
    if not path.is_file():
        raise FormatError(label + ' is missing: ' + str(path))
    return path


def _repo_artifact(value, label):
    # A clean checkout has no artifact yet. Validate its destination before
    # allowing replay to create it.
    path = (ROOT / value).resolve()
    try:
        path.relative_to(ROOT.resolve())
        path.relative_to((ROOT / 'build/link').resolve())
    except ValueError as exc:
        raise FormatError(label + ' must be stored under build/link') from exc
    return path


def _json_digest(value):
    return sha256(json.dumps(value, sort_keys=True, separators=(',', ':')).encode('utf-8'))


def source_identity():
    """All construction inputs are tracked. The recovered object set may grow."""
    fixed = [DEF_SOURCE, *STRUCTURAL_SOURCES, 'layout/toolchain.json',
             'tools/link_lane.py', 'tools/ne.py', 'tools/omf.py',
             'tools/assembler.py', 'tools/compiler.py', 'tools/common.py']
    return {name: identity(_repo_file(name, 'LINK source')) for name in fixed}


def require_source_identity(expected, current=None):
    if not isinstance(expected, dict) or (current or source_identity()) != expected:
        raise FormatError('LINK source identity changed since admission')


def toolchain_identity():
    """Verify the tool lock and bind the actual assembler, linker, runner and stub."""
    lock_path = ROOT / 'layout/toolchain.json'
    lock = read_json(lock_path)
    compiler.verify_lock(lock)
    selected = [lock['runner'], LINKER, lock['assemblers'][ASSEMBLER]['executable']]
    actual = {name: identity(_repo_file(name, 'LINK toolchain input')) for name in selected}
    if any(actual[name] != lock['files'].get(name) for name in selected):
        raise FormatError('unlocked LINK toolchain input')
    actual[WINSTUB] = identity(_repo_file(WINSTUB, 'pinned WINSTUB'))
    if actual[WINSTUB] != WINSTUB_PIN:
        raise FormatError('pinned WINSTUB identity mismatch')
    return {'toolchain_lock': identity(lock_path), 'files': actual,
            'winstub_pin': WINSTUB_PIN}


def require_toolchain_identity(expected, current=None):
    if not isinstance(expected, dict) or (current or toolchain_identity()) != expected:
        raise FormatError('LINK toolchain identity changed since admission')


def _region(image, kind):
    rows = [row for row in image['file_regions'] if row['kind'] == kind]
    if len(rows) != 1:
        raise FormatError('LINK input must contain exactly one %s region' % kind)
    row = rows[0]
    if not isinstance(row.get('start'), int) or not isinstance(row.get('end'), int) or row['end'] <= row['start']:
        raise FormatError('LINK %s region has invalid parser boundaries' % kind)
    return row


def _range(row):
    return {'start': row['start'], 'end': row['end'], 'size': row['end'] - row['start']}


def prove_regions(oracle_raw, candidate_raw):
    """Return the only complete parser-derived ranges this lane can credit."""
    oracle = ne.parse(oracle_raw)
    candidate = ne.parse(candidate_raw)
    claims = []
    for kind in CLAIMED_REGION_KINDS:
        oracle_region = _region(oracle, kind)
        candidate_region = _region(candidate, kind)
        oracle_range, candidate_range = _range(oracle_region), _range(candidate_region)
        if oracle_range['size'] != candidate_range['size']:
            raise FormatError('fresh LINK %s region has a different size' % kind)
        expected = oracle_raw[oracle_range['start']:oracle_range['end']]
        actual = candidate_raw[candidate_range['start']:candidate_range['end']]
        if actual != expected:
            raise FormatError('fresh LINK %s region differs from the oracle' % kind)
        claims.append({'kind': kind, 'oracle_range': oracle_range,
                       'output_range': candidate_range, 'sha256': sha256(actual)})
    return claims


def validate_claims(proof, oracle_raw, candidate_raw):
    """Reparse both files; reject malformed, extra, shifted, or unequal claims."""
    if proof.get('scope') != SCOPE:
        raise FormatError('LINK proof scope is malformed')
    claims = proof.get('regions')
    if not isinstance(claims, list) or [row.get('kind') for row in claims] != list(CLAIMED_REGION_KINDS):
        raise FormatError('LINK proof claims a region outside the proven set')
    oracle, candidate = ne.parse(oracle_raw), ne.parse(candidate_raw)
    for row, kind in zip(claims, CLAIMED_REGION_KINDS):
        oracle_range = _range(_region(oracle, kind))
        output_range = _range(_region(candidate, kind))
        if row.get('oracle_range') != oracle_range or row.get('output_range') != output_range:
            raise FormatError('LINK %s range differs from parsed file regions' % kind)
        actual = candidate_raw[output_range['start']:output_range['end']]
        expected = oracle_raw[oracle_range['start']:oracle_range['end']]
        if (len(actual) != output_range['size'] or actual != expected or
                sha256(actual) != row.get('sha256')):
            raise FormatError('LINK %s bytes differ from the admitted oracle range' % kind)
    return claims


def _run_link(out):
    lock = read_json(ROOT / 'layout/toolchain.json')
    def_path = ROOT / DEF_SOURCE
    shutil.copyfile(def_path, out / 'SIMANTW.DEF')
    input_identities = {'SIMANTW.DEF': identity(out / 'SIMANTW.DEF')}
    objects = []
    assemblies = []
    for source in STRUCTURAL_SOURCES:
        obj, receipt = assembler.assemble_source(ROOT / source, ASSEMBLER)
        assembler.validate_receipt(receipt)
        name = Path(source).stem + '.OBJ'
        shutil.copyfile(obj, out / name)
        if identity(out / name) != receipt['object_identity']:
            raise FormatError('structural LINK object identity changed: ' + name)
        objects.append(name)
        input_identities[name] = receipt['object_identity']
        # Retain reproducible evidence, never temporary paths or timings.
        assemblies.append({key: receipt[key] for key in
                           ('assembler', 'flags', 'source', 'source_identity', 'object_identity')})
    stub_source = _repo_file(WINSTUB, 'pinned WINSTUB')
    if identity(stub_source) != WINSTUB_PIN:
        raise FormatError('pinned WINSTUB identity mismatch')
    shutil.copyfile(stub_source, out / 'WINSTUB.EXE')
    input_identities['WINSTUB.EXE'] = identity(out / 'WINSTUB.EXE')
    response = ('+'.join(objects) + ',\nSIMANTW.EXE,\nSIMANTW.MAP,\n,\n'
                'SIMANTW.DEF /NOD /NOI /MAP /NOPACKCODE;\n')
    (out / 'SIMANTW.RSP').write_text(response, encoding='ascii', newline='\n')
    input_identities['SIMANTW.RSP'] = identity(out / 'SIMANTW.RSP')
    runner = _repo_file(lock['runner'], 'LINK DOS runner')
    linker = _repo_file(LINKER, 'LINK 5.30')
    command = [str(runner), '-d', str(linker), '@SIMANTW.RSP']
    try:
        env = {k: v for k, v in os.environ.items() if k.upper() in ('SYSTEMROOT', 'WINDIR', 'COMSPEC')}
        result = subprocess.run(command, cwd=out, env=env, capture_output=True, timeout=300)
    except subprocess.TimeoutExpired as exc:
        raise FormatError('fresh LINK 5.30 run timed out') from exc
    log = (result.stdout + result.stderr).decode('latin1', errors='replace')
    (out / 'LINK.LOG').write_text(log, encoding='latin1')
    output = out / 'SIMANTW.EXE'
    if result.returncode != 0 or not output.is_file():
        raise FormatError('fresh LINK 5.30 run failed: ' + '\n'.join(log.splitlines()[-16:]))
    return output, {
        'command': [lock['runner'], '-d', LINKER, '@SIMANTW.RSP'],
        'exit_code': result.returncode,
        'linker': identity(linker),
        'runner': identity(runner),
        'definition': identity(def_path),
        'assemblies': assemblies,
        'object_count': len(objects),
        'input_identities': input_identities,
        'link_log_tail': '\n'.join(log.splitlines()[-20:]),
    }


def _copy_immutable(source, destination):
    destination.parent.mkdir(parents=True, exist_ok=True)
    if destination.exists():
        if identity(destination) != identity(source):
            raise FormatError('LINK admission artifact exists with different bytes: ' + str(destination))
    else:
        shutil.copyfile(source, destination)
        if identity(destination) != identity(source):
            raise FormatError('LINK admission artifact copy did not verify: ' + str(destination))


def compile_admission(work_root=None, store=True):
    """Regenerate the structural input and run the pinned LINK executable fresh."""
    sources = source_identity()
    tools = toolchain_identity()
    oracle_raw = fixture(ORACLE)
    oracle = ne.parse(oracle_raw)
    base = Path(work_root) if work_root is not None else ROOT / 'build/link/admission-runs'
    if not base.is_absolute():
        base = ROOT / base
    base = base.resolve()
    try:
        base.relative_to(ROOT.resolve())
    except ValueError as exc:
        raise FormatError('LINK admission work directory must stay inside the repository') from exc
    base.mkdir(parents=True, exist_ok=True)
    run_root = Path(tempfile.mkdtemp(prefix='fresh-', dir=base))
    candidate_path, run = _run_link(run_root)
    candidate_raw = candidate_path.read_bytes()
    candidate = ne.parse(candidate_raw)
    if candidate['resources']:
        raise FormatError('structural LINK input unexpectedly contains resources')
    if candidate['header']['segment_count'] != 10 or len(candidate['modules']) != 6:
        raise FormatError('fresh LINK output has unexpected segment or module geometry')
    regions = prove_regions(oracle_raw, candidate_raw)
    if len(regions) != 5:
        raise FormatError('LINK admission did not prove exactly five complete regions')
    require_source_identity(sources)
    output_ident = identity(candidate_path)
    token = _json_digest({'sources': sources, 'toolchain': tools, 'output': output_ident,
                           'inputs': run['input_identities'], 'regions': regions})
    admission_id = 'link-' + token[:16]
    artifact = LINK_ADMISSION_ROOT / admission_id / 'SIMANTW.EXE'
    if store:
        _copy_immutable(candidate_path, artifact)
        output_path = artifact
    else:
        output_path = candidate_path
    return {
        'id': admission_id,
        'scope': SCOPE,
        'sources': sources,
        'toolchain': tools,
        'output': {'path': output_path.relative_to(ROOT).as_posix(),
                   'identity': identity(output_path)},
        'regions': regions,
        'uncredited_region_kinds': sorted({row['kind'] for row in oracle['file_regions']} - set(CLAIMED_REGION_KINDS)),
        'fresh_run': run,
    }


def replay_admission(proof):
    """Freshly rerun LINK and require the admitted bytes, inputs, and claims."""
    require_source_identity(proof.get('sources'))
    require_toolchain_identity(proof.get('toolchain'))
    fresh = compile_admission(store=False)
    if fresh['fresh_run']['input_identities'] != proof.get('fresh_run', {}).get('input_identities'):
        raise FormatError('fresh LINK replay inputs differ')
    if fresh['id'] != proof.get('id'):
        raise FormatError('fresh LINK replay admission id differs')
    if fresh['output']['identity'] != proof.get('output', {}).get('identity'):
        raise FormatError('fresh LINK replay output identity differs')
    if fresh['regions'] != proof.get('regions'):
        raise FormatError('fresh LINK replay region proof differs')
    replay_path = _repo_file(fresh['output']['path'], 'fresh LINK output')
    artifact = _repo_artifact(proof.get('output', {}).get('path', ''), 'LINK admission output')
    if artifact != LINK_ADMISSION_ROOT / fresh['id'] / 'SIMANTW.EXE':
        raise FormatError('unexpected LINK replay destination')
    _copy_immutable(replay_path, artifact)
    if identity(artifact) != proof['output']['identity']:
        raise FormatError('stored LINK replay artifact identity differs')
    return {'result': 'REPLAYED_EXACT', 'id': proof['id'],
            'output': proof['output']['identity'], 'regions': len(proof['regions'])}


def load_admission(record, require_artifacts=True):
    """Load the ledger-referenced proof and its immutable structural LINK output."""
    if not record:
        return None, None
    try:
        proof_path = _repo_file(record.get('promotion_evidence', ''), 'LINK promotion proof')
        if identity(proof_path) != record.get('proof_identity'):
            raise FormatError('LINK promotion proof identity differs from the recovery ledger')
        proof = read_json(proof_path)
        if proof.get('id') != record.get('id') or proof.get('scope') != SCOPE:
            raise FormatError('LINK promotion proof is malformed')
        if record.get('source_identity') != proof.get('sources') or record.get('toolchain_identity') != proof.get('toolchain'):
            raise FormatError('LINK recovery record disagrees with the promotion proof')
        require_source_identity(proof.get('sources'))
        require_toolchain_identity(proof.get('toolchain'))
        output_path = _repo_artifact(proof.get('output', {}).get('path', ''), 'LINK admission output')
        output = None
        if require_artifacts and not output_path.exists():
            replay_admission(proof)
        if require_artifacts or output_path.exists():
            if identity(output_path) != proof.get('output', {}).get('identity'):
                raise FormatError('LINK admission output identity changed since admission')
            output = output_path.read_bytes()
            oracle_raw = fixture(ORACLE)
            validate_claims(proof, oracle_raw, output)
        return proof, output
    except (FormatError, OSError, KeyError, TypeError, ValueError) as exc:
        return None, 'LINK admission invalid: ' + str(exc)
