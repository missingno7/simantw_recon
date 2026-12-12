"""Receipt-bound transfers of initialized data from fragment proofs to units.

Both complete object proofs remain mandatory. The old object supplies any
untouched suffix, and its symbol recipes remain independently verifiable.
Only the initialized positions actually proved by the receiver change owner.
"""
from pathlib import Path
import re

from common import FormatError, ROOT, identity


def require(ok, message):
    if not ok:
        raise FormatError(message)


def ranges(keys):
    """Canonical half-open [segment, start, stop] triples."""
    result = []
    for sg, off in sorted(keys):
        if result and result[-1][0] == sg and result[-1][2] == off:
            result[-1][2] += 1
        else:
            result.append([sg, off, off + 1])
    return result


def prefixes(comparison):
    return {(r['segment'], p) for r in comparison.get('private_far_evidence', [])
            for p in range(r['base'], r['base'] + r['zero_prefix'])}


def transfer(source, donor, receiver, left, right, prefix):
    shared = left.keys() & right.keys()
    held = left.keys() & prefix
    require(shared and not shared & held, 'no distinct initialized transfer from ' + source)
    for k in shared:
        require(left[k] == right[k], 'different byte or loader role at %04X:%04X' % k)
    for k in held:
        require(left[k] == (0, False), 'unproved private prefix at %04X:%04X' % k)
    return dict(source=source, donor=donor, receiver=receiver,
                initialized=ranges(shared), retained_prefix=ranges(held))


def checked_transfers(records, manifest, recovery, measured):
    """Reconstruct every transfer from the actual two independently verified objects."""
    if not records:
        return {}, {}
    objects = {}
    for row in manifest['game_objects']:
        objects.setdefault(row['identity']['sha256'], []).append(row)
    cache = {}

    def resolve(digest, data):
        require(digest in objects, 'missing object for recorded ownership transfer ' + digest)
        if digest not in cache:
            rows = objects[digest]
            path = ROOT / rows[0]['object']
            require(identity(path)['sha256'] == digest, 'transfer object identity changed')
            require(digest in measured, 'incomplete member for transfer ' + digest)
            module, cmp, placed = measured[digest]
            code = any(s['class'] == 'CODE' and s['length'] for s in module['segments'])
            cache[digest] = code, cmp, placed
        code, cmp, placed = cache[digest]
        require(code != data, 'ownership transfer must be data to code')
        return cmp, placed

    cuts, allowed = {}, {}
    used = set()
    for rec in records:
        donor, receiver = rec['donor'], rec['receiver']
        _, left = resolve(donor, True)
        comparison, right = resolve(receiver, False)
        require(all(recovery['targets'][r['symbol']].get('comparison') == 'data_member'
                    and Path(recovery['targets'][r['symbol']]['source']).stem == rec['source']
                    and r['receipt']['source'] == recovery['targets'][r['symbol']]['source']
                    for r in objects[donor]), 'wrong donor recipe for ' + donor)
        prefix = prefixes(comparison)
        require(rec == transfer(rec['source'], donor, receiver, left, right, prefix),
                'recorded ownership ranges differ from complete proofs')
        shared = left.keys() & right.keys()
        covered = shared | (left.keys() & prefix)
        require(not used.intersection(covered), 'duplicate transfer of the same positions')
        used.update(covered)
        cuts.setdefault(donor, set()).update(shared)
        allowed[receiver, donor] = covered
    return cuts, allowed


YELLOW = 'tu_simant1_75F4_DoAntSimY_5_reviewed-4c5876fc17'
YELLOW_OBJECT = '2ffb245b3dd285ad897ab00c35c9b8641c338d909a36151c2cfbc7901a403324'
YELLOW_SOURCE = '4c5876fc17df25c829a13481efa4013cd195ded50ef75aef9ba4545855bd0fea'


def scaffold_correction(row, target, module, comparison, exe, symbols):
    """One historical correction, pinned to both the old source and old OMF."""
    import tu_assembly
    source = ROOT / target['source']
    require(source.stem == YELLOW and identity(source)['sha256'] == YELLOW_SOURCE
            and row['identity']['sha256'] == YELLOW_OBJECT
            and identity(ROOT / row['object']) == row['identity'], 'unreviewed scaffold identity')
    text = source.read_text(encoding='latin1')
    scaffold = target['scaffold']
    require(scaffold['segment'] == 'POOLSTUB_TEXT', 'missing reserved scaffold')
    gap = tu_assembly.reviewed_zero_gap(text, dict(stubs=[dict(function=s) for s in scaffold['stand_ins']]),
        '60:scaffoldZero0,scaffoldZero1,scaffoldZero2:pool_stub_ZeroGap')
    for i in range(3):
        require(len(re.findall(r'\bscaffoldZero%d\b' % i, text)) == 2, 'extra scaffold use')
    tu_assembly.check_reviewed_zero_gaps(module, dict(private_zero_gaps=[gap]))
    part, = [c for c in comparison['contributions'] if c['segment'] == 'CONST']
    require((part['original_segment'], part['original_offset'], part['length']) == (10, 0xC3AC, 80),
            'scaffold CONST moved')
    lo, hi = 0xC3E8, 0xC3EE
    require(not any(lo <= p['offset'] < hi for p in symbols['segments'][9]['symbols'])
            and not any(q < hi and lo < q + r['width'] for r in exe['segments'][9]['relocations']
                        for q in r['sites']), 'scaffold contains public or loader field')
    return {(10, i) for i in range(lo, hi)}
