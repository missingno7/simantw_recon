"""Private MSC FAR_DATA placed by independently anchored selectors and offsets."""
from common import FormatError


def _require(ok, reason):
    if not ok:
        raise FormatError('private FAR_DATA: ' + reason)


def _relocations(segment, lo, hi):
    return [(at, r) for r in segment['relocations'] for at in r['sites']
            if at < hi and lo < at + r['width']]


def infer(module, data, raw, image, symbols, placements, anchors):
    """Use only previously placed code and its DGROUP pool. Never scan for a fit."""
    index, length = data['index'], data['length']
    segments = module['segments']
    _require(data['acbp'] == 0x68 and not data['overlay'] and
             not any(index in g['segments'] for g in module['groups']) and
             not any(p['segment'] == index for p in module['publics']),
             'expected paragraph-aligned private PUBLIC contribution outside groups')
    _require(len(data['initialized_ranges']) == 1, 'expected initialized suffix')
    prefix, end = data['initialized_ranges'][0]
    _require(0 <= prefix < end == length, 'expected initialized suffix')
    selectors, offsets, pools, direct = [], [], set(), set()
    seen = set()
    occupied = set()
    for f in module['fixups']:
        for i in range(f['offset'], f['offset'] + f['width']):
            key = (f['segment'], i)
            _require(key not in occupied, 'overlapping object fixups')
            occupied.add(key)
    for f in module['fixups']:
        if f['target_method'] != 0 or f['target_index'] != index:
            continue
        src, p, loc = f['segment'], f['offset'], f['location_type']
        source = segments[src - 1]
        _require(src in placements and src != index and f['frame_method'] == 5
                 and not f['self_relative'] and f['width'] == 2 and loc in (1, 2)
                 and any(a <= p and p + 2 <= b for a, b in source['initialized_ranges']),
                 'unplaced or invalid reference')
        code = source['class'] == 'CODE' and src in anchors
        pool = source['class'] == source['name'] == 'CONST' and placements[src][0] == 10
        _require(code or (loc == 2 and pool), 'unexpected source')
        sg, start = placements[src]
        ns = image['segments'][sg - 1]
        site = start + p
        _require(0 <= site <= ns['logical_size'] - 2 and
                 all((sg, i) not in seen for i in (site, site + 1)), 'bad or overlapping site')
        _require((ns['kind'] == 'CODE' if code else ns['kind'] == 'DATA')
                 and ns['file_offset'] + site + 2 <= len(raw), 'wrong or truncated source segment')
        seen.update(((sg, site), (sg, site + 1)))
        add = int.from_bytes(bytes.fromhex(source['data_hex'])[p:p+2], 'little') + f['displacement']
        rel = _relocations(ns, site, site + 2)
        if loc == 2:
            _require(add == 0 and len(rel) == 1 and rel[0][0] == site, 'missing or ambiguous selector')
            r = rel[0][1]
            target = r['target']
            _require(r['source_type'] == 2 and not r['additive'] and target['kind'] == 'internal'
                     and target['offset'] == 0, 'invalid selector relocation')
            selectors.append([sg, site, target['segment']])
            (direct if code else pools).add(src)
        else:
            _require(not rel and 0 <= add < length, 'relocated offset or out-of-range addend')
            at = ns['file_offset'] + site
            value = int.from_bytes(raw[at:at+2], 'little')
            offsets.append([sg, site, add, value])
    _require(direct and pools and len({r[2] for r in selectors}) == 1, 'need agreeing direct and pooled selectors')
    # A placed pool must come from the normal public-code -> DGROUP
    # constraint pass, never from this inference or from another private pool.
    for pool in pools:
        _require(any(f['segment'] in anchors and segments[f['segment'] - 1]['class'] == 'CODE'
                     and f['target_method'] == 0 and f['target_index'] == pool and
                     f['location_type'] == 1 and not f['self_relative'] and f['frame_method'] == 1
                     and module['groups'][f['frame_index'] - 1]['name'] == 'DGROUP'
                     for f in module['fixups']), 'pool lacks independent code anchor')
    bases = {value - add for _, _, add, value in offsets}
    _require(len({r[2] for r in offsets}) >= 2 and len(bases) == 1, 'need converging distinct offsets')
    base, = bases
    sg = selectors[0][2]
    _require(1 <= sg <= min(len(image['segments']), len(symbols['segments'])), 'unknown selector')
    ns, syms = image['segments'][sg - 1], symbols['segments'][sg - 1]
    stop = base + length
    _require(ns['kind'] == 'DATA' and syms['number'] == sg and syms['name'] in ('SIMANT_DATA_GROUP', 'PACK')
             and base >= 0 and base % 16 == 0 and stop <= min(ns['logical_size'], 65536)
             and ns['file_offset'] + stop <= len(raw), 'wrong segment, alignment or bounds')
    _require(not any(base <= p['offset'] < stop for p in syms['symbols']), 'contains MAPSYM public')
    for other, (dest, pos) in placements.items():
        size = segments[other - 1]['length']
        _require(not size or dest != sg or pos >= stop or pos + size <= base, 'intra-member overlap')
    at = ns['file_offset'] + base
    _require(not any(raw[at:at+prefix]), 'nonzero implicit prefix')
    # The existing comparison checks all initialized literals and pointers.
    # Require exactly one independently framed DGROUP pointer per loader site.
    sites = set()
    for f in module['fixups']:
        if f['segment'] != index:
            continue
        p = f['offset']
        _require(f['location_type'] == 3 and f['width'] == 4 and not f['self_relative']
                 and f['frame_method'] == 1 and module['groups'][f['frame_index']-1]['name'] == 'DGROUP'
                 and f['target_method'] == 0 and f['target_index'] in placements
                 and placements[f['target_index']][0] == 10 and prefix <= p <= length - 4
                 and all(abs(base + p + 2 - x) >= 4 for x in sites), 'invalid far pointer')
        dst = segments[f['target_index'] - 1]
        add = int.from_bytes(bytes.fromhex(data['data_hex'])[p:p+2], 'little') + f['displacement']
        _require(f['target_index'] in module['groups'][f['frame_index']-1]['segments']
                 and 0 <= add < dst['length'], 'pointer outside DGROUP contribution')
        sites.add(base + p + 2)
    rel = _relocations(ns, base, stop)
    _require(len(rel) == len(sites) and {at for at, r in rel if r['source_type'] == 2} == sites,
             'unexpected loader fields')
    return dict(segment_index=index, segment=sg, base=base, length=length, zero_prefix=prefix,
                selectors=selectors, offsets=offsets)



def check_owners(members, zero_claims, approvals=None):
    """Check projected owners including chain sites and uncredited holes.

    The matcher alone knows one object. Only the image has all retained
    proofs. A superseded object must leave the manifest before this test.
    No implicit prefix is turned into initialized bytes by this check.
    """
    for owner, evidence, _ in members:
        for record in evidence:
            sg, lo = record['segment'], record['base']
            hi = lo + record['length']
            for other, extra, parts in members:
                if other == owner:
                    continue
                ranges = [(e['base'], e['base'] + e['length']) for e in extra if e['segment'] == sg]
                for part in parts:
                    if part['original_segment'] == sg:
                        start = part['original_offset']
                        ranges.extend((start + a, start + b) for a, b in part['initialized_ranges'])
                for a, b in ranges:
                    allowed = (approvals or {}).get((owner, other), ())
                    for pos in range(max(a, lo), min(b, hi)):
                        _require((sg, pos) in allowed, 'overlap at %04X:%04X with %s' % (sg, pos, other))
            for pos in range(lo, hi):
                _require(zero_claims.get((sg, pos), owner) == owner,
                         'zero-fill overlap at %04X:%04X' % (sg, pos))
