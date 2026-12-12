"""Private file-backed gaps in reviewed, independently placed SEGDEFs.

These are uninitialized regions inside ordinary DATA, CONST or FAR_DATA,
not inter-object padding, COMMON, ORG spacers in code, _BSS or COMDEF.
Derive every gap from the pinned OMF initialized ranges. The table limits
eligibility to reviewed objects and checks placement, never supplies bytes.
"""
from common import FormatError

REVIEW = {
    # /Zi counterparts. The same placement and gap proof still applies.
    ('5014316200ed6b4605262300d3014a9e0dadca3615eea40016e8fb0b8c8a8a3a', '_DATA'): (10, 5178, 196),
    ('8f4a6c0c2af79cc5f8b7869f85739751b77a84874bf27e70ec439ff0334c735f', '_DATA'): (10, 7038, 62),
    ('09dcf768ff14917556a44db9a50faf43293a81c56e61100e9a858e361967c0f1', '_DATA'): (10, 47668, 174),
    ('1a30df03111ae57b9d68c8da4a1211dab403c81c3635fca1b5b6a64401d86e54', 'INPUT8_DATA'): (9, 29232, 40),
    ('1a30df03111ae57b9d68c8da4a1211dab403c81c3635fca1b5b6a64401d86e54', '_DATA'): (10, 47842, 38),
    ('22c121b5c9751ef00b579b240ff07acf05b3f6e03de882391bd8f843c8491172', 'CONST'): (10, 50092, 80),
    ('46c6d850b67bb89776045b0c255c24add387f34c4f0cb6898012e83985c59260', '_DATA'): (10, 5624, 142),
    ('2110d78f87ca8141ebf91d0ad49fd805496098a8269ce954fc71083267cf1284', '_DATA'): (10, 8980, 85),
    ('9f9a5490e77d8e16585e5caab762714c5303977f4f1e738f4c29204b829d948f', '_DATA'): (10, 48396, 268),
    # M0 refit. Identical anchored _DATA, still only [691,692) and [869,870).
    ('1ef9bbb62734941f1bdab6279f17b77246d94c5b0e60bc9fc793e93ccc8b29df', '_DATA'): (10, 0x0010, 2121),
    ('41e7d2b275ce8ca7091ab2db28d1be34025e51346db6f00f9d0489095f2f3017', '_DATA'): (10, 0x0010, 2121),
    ('f400ea6ad6e4f94c70e9499f21deee6f0281b3e449d99f24df7138f685b3184d', '_DATA'): (10, 0x098A, 357),
    ('e3c7eb77ffb25618039dae912d4ee62018e584560e5fb35ac5a38017f26beca5', '_DATA'): (10, 0x0AF0, 2378),
    ('030979b41e8b3fdb3f2e485ef54c9ea4b61284ab3d6b77c613f3b9735f91b5ed', '_DATA'): (10, 0x143A, 196),
    ('8283c68213c3d5b279f5012d7c09e20c6a39815eda2f1c1dc0344a38394554f6', '_DATA'): (10, 0x15F8, 142),
    ('1bddb939b5a55b0ff5adabd63202f74d7351b9c1a56dbacc5372e417f795be9b', '_DATA'): (10, 0x1B7E, 62),
    ('d73bffca4d9eac33144d2f1bd4c0849715990df85b71bd7571027b9faeebfdc9', '_DATA'): (10, 0x2314, 85),
    ('ea36686937387fa4aef59be3bc2dc0d0c4bd381f344181602952f0b8d65570e2', 'INPUT6_DATA'): (9, 0x7230, 40),
    ('88c1dbfb0b30f644a99eb8d477dddebd2958bd26e1cfa20919805db724b6ad67', '_DATA'): (10, 0xB0D4, 11),
    ('ed0c4770aa8a794159d779d6056e463b7f4610784dd39e88c540a19a82bdd8ad', '_DATA'): (10, 0xB15C, 37),
    ('c0f3105a311cbaeb80639f50d4a4aef6d7ad606312bf40e4f2328ea699e556a7', '_DATA'): (10, 0xB18E, 73),
    ('95eb826028d05ecd152c8e08539a868e9c0323a5a2e66671d0bb2abda8a28dd0', '_DATA'): (10, 0xBA34, 174),
    ('ea36686937387fa4aef59be3bc2dc0d0c4bd381f344181602952f0b8d65570e2', '_DATA'): (10, 0xBAE2, 38),
    ('4383f66aabd78d2a87f650c9cb48eae53cc8caef2d1740b0fa6c237a3ce3c3a6', '_DATA'): (10, 0xBD0C, 268),
    ('32d0967bc63bf9fe2adde40af4eb099420bd6aa45fe4d5ec092ed4c43e705074', 'CONST'): (10, 0xC3AC, 80),
}


def require(ok, why):
    if not ok:
        raise FormatError('private data fill: ' + why)


def gaps(length, runs):
    cursor = 0
    for start, stop in runs:
        require(cursor <= start < stop <= length, 'invalid initialized runs')
        if start > cursor:
            yield cursor, start
        cursor = stop
    if cursor < length:
        yield cursor, length


def candidates(module, comparison, raw, exe, sym):
    for c in comparison['contributions']:
        spec = REVIEW.get((module['sha256'], c['segment']))
        if not spec:
            continue
        sg, base, size = spec
        i = c['segment_index']
        part = module['segments'][i-1]
        kind, acbp = {'_DATA': ('DATA', 0x48), 'CONST': ('CONST', 0x48),
                      'INPUT6_DATA': ('FAR_DATA', 0x68), 'INPUT8_DATA': ('FAR_DATA', 0x68)}[c['segment']]
        require(comparison['result'] in ('CONFIRMED_MEMBER', 'STRONGLY_SUPPORTED_MEMBER')
                and not comparison['issues'] and not comparison['scaffold_segments']
                and (c['original_segment'], c['original_offset'], c['length']) == spec
                and (part['index'], part['name'], part['class'], part['acbp'], part['length']) ==
                    (i, c['segment'], kind, acbp, size)
                and part['initialized_ranges'] == c['initialized_ranges']
                and not part['overlay'], 'member, SEGDEF or placement changed')
        require(comparison['anchors'].get(i) or i in comparison['private_constraint_placements'],
                'no public or independent references')
        if sg == 9:
            evidence = [r for r in comparison.get('private_far_evidence', [])
                        if r['segment_index'] == i]
            require(len(evidence) == 1 and evidence[0]['segment'] == sg and
                    evidence[0]['base'] == base and evidence[0]['zero_prefix'] == 8 and
                    {r[2] for r in evidence[0]['offsets']} == {0, 2, 4, 6, 8},
                    'missing selector and offset proof')
        section = exe['segments'][sg-1]
        require(section['kind'] == 'DATA' and 0 <= base <= section['logical_size'] - size,
                'not file-backed')
        for lo, hi in gaps(size, part['initialized_ranges']):
            a, b = base + lo, base + hi
            require(not any(p['segment'] == i and lo <= p['offset'] < hi for p in module['publics'])
                    and not any(a <= p['offset'] < b for p in sym['segments'][sg-1]['symbols']),
                    'public inside fill')
            require(not any(f['segment'] == i and f['offset'] < hi and lo < f['offset'] + f['width']
                            for f in module['fixups'])
                    and not any(q < b and a < q+r['width'] for r in section['relocations']
                                for q in r['sites']), 'fixup inside fill')
            start = section['file_offset'] + a
            require(raw[start:start+b-a] == bytes(b-a), 'nonzero or truncated')
            yield sg, a, b


def check_exclusive(sg, a, b, spans):
    # Also reject an uninitialized reservation in a second contribution.
    require(sum(s == sg and lo < b and a < hi for s, lo, hi in spans) == 1,
            'overlapping contribution')
