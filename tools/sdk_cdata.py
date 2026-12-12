"""LINK 5.30 calibration for the SDK300 floating-point startup COMMON."""
from common import FormatError, Reader
import omf

FIXUPS = '8e1697d42457281fe9b6a1e636e85ae5eadaa88a8b13d9feecba502e5f0981d0'
MATH = 'aeb5b5ba4d2b8daeb4698a0ba7a3fdcf3be3e2feefcc109fd2c5e44151035cfc'
START = 'e505910e91b00ba2d93ca51d560806527557737ecedd90822556880d122cf084'
CRT = '97c979d5e359d0afaf7e5fd6068ad850782edb7ac9be2f87a2bf0d3184fdfb41'
SIGNAL = '0aa310f6d40a430f924bc20579ddc6bdc353e7d73c8fc872f68d43b2c354d87e'
BUNDLE = {START, CRT, SIGNAL, FIXUPS}
TASK_RULE = 'calibrated SDK300 fixups.ASM absolute __fptaskdata far pointer'


def require(ok, why):
    if not ok:
        raise FormatError('SDK CDATA: ' + why)


def placement(m, modules, raw, exe, sym, imports):
    """Only this exact member. Normal member comparison checks all three fixups."""
    def sdk(lib, index, digest):
        rows = [r['module'] for r in modules if r['library_order'] == lib and r['ordinal'] == index]
        require(len(rows) == 1 and rows[0]['sha256'] == digest, 'SDK member changed')
        return rows[0]

    require(m == sdk(1, 8, FIXUPS), 'changed fixup records')
    crt = sdk(0, 2, CRT)
    start = sdk(0, 0, START)
    sig = sdk(1, 47, SIGNAL)
    math = sdk(1, 0, MATH)
    require(any(p['name'] == '__fpsignal' and p['segment'] == 1 and p['offset'] == 0
                for p in sig['publics']), 'signal public')
    require(any(p['name'] == '__fpinit' and p['segment'] == 2 and p['offset'] == 2
                for p in crt['publics']), 'startup public')
    for part in (crt['segments'][1], m['segments'][2]):
        require((part['name'], part['class'], part['combine'], part['length']) ==
                ('CDATA', 'DATA', 6, 14), 'common extent')
    for p in m['publics'] + [p for p in start['publics'] if p['name'] == '__fptaskdata']:
        require([q['offset'] for q in sym['absolute_symbols'] if q['name'] == p['name']] ==
                [p['offset']], 'absolute ' + p['name'])

    def unique(name, sg):
        hits = [(s['number'], p['offset']) for s in sym['segments']
                for p in s['symbols'] if p['name'] == name]
        require(len(hits) == 1 and hits[0][0] == sg, 'ambiguous ' + name)
        return hits[0][1]

    base = unique('__fpinit', 10) - 2
    require(base + 14 + 12 == unique('___aDBswpflg', 10), 'XI/XP boundary')
    signal = unique('__fpsignal', 4)
    require(exe['segments'][3]['kind'] == 'CODE', 'signal segment')
    record = Reader(bytes.fromhex(math['comments'][0]['data_hex']))
    require((record.u8(), record.u8(), record.name(), record.name().upper(), record.u16()) ==
            (1, 1, '__fpmath', 'WIN87EM', 1), 'import record')
    target = dict(kind='import', module='WIN87EM', ordinal=1)
    require(imports.get('__fpmath', target) == target, 'import conflict')
    data = exe['segments'][9]
    require(data['kind'] == 'DATA' and 0 <= base <= data['logical_size'] - 14, 'extent')
    roles = [(p-base, r['source_type'], r['width'], r['additive'], r['target'])
             for r in data['relocations'] for p in r['sites']
             if p < base+14 and base < p+r['width']]
    require(sorted(roles, key=lambda x:x[0]) == [
        (2, 3, 4, False, target),
        (12, 2, 2, False, dict(kind='internal', segment=4, offset=0))], 'loader roles')
    at = data['file_offset'] + base
    # The chain owns only the low word of the imported pointer. The high
    # word stays zero. LINK 5.30 leaves the following LOC3 pointer null
    # for the startup absolute sentinel 9876h, not a 9876h offset.
    require(raw[at+4:at+12] == bytes(6) + signal.to_bytes(2, 'little'), 'pointer literals')
    return (10, base), dict(imports, __fpmath=target)


def fold(measured):
    """The two zeros initialized by both combine-6 records count just once."""
    require(BUNDLE <= measured.keys(), 'missing startup, CRT or signal proof')
    for digest in BUNDLE:
        mod, cmp, placed = measured[digest]
        require(mod['sha256'] == digest and not cmp['issues'] and
                cmp['result'] in ('CONFIRMED_MEMBER', 'STRONGLY_SUPPORTED_MEMBER'), 'member proof')
    crt, fix = measured[CRT], measured[FIXUPS]
    def common(row, size):
        parts = [c for c in row[1]['contributions'] if c['segment'] == 'CDATA']
        require(len(parts) == 1 and parts[0]['original_segment'] == 10 and
                parts[0]['length'] == 14 and parts[0]['initialized_ranges'] == [[0, size]],
                'initialized ranges')
        return parts[0]['original_offset']
    base = common(crt, 2)
    require(common(fix, 14) == base, 'common base')
    shared = {(10, base), (10, base+1)}
    require(crt[2].keys() & fix[2].keys() == shared and
            all(crt[2][k] == fix[2][k] == (0, False) for k in shared), 'common conflict')
    return shared
