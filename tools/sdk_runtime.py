"""Read the six SDK 3.00 helpers with MASM return overlays.

The general parser is a pinned input of the structural LINK proof. Keep
that reader unchanged. These exact members have just two SEGDEFs, one
text stream and at most one external word fixup. Consume the original
records in order. Never rewrite a library member or its identity.
"""
import omf
from common import FormatError, Reader, sha256

# Full member digest -> (overlap positions, RETF argument size).
OVERLAYS = {'a9fb2fc082fa313e3bda8f9356227c6516dfe1c252eb2e5c7790f3d403318bee': ((29,), 8),
 'bdf37d3e13ce899522f9dbed9578cd2bb6f9d15e37ce05e2dc0acb277060f59a': ((29,), 6),
 'd8822a76aac196541594109c77e8a91f4252d211d3e15096f9731dbd745a89dc': ((22, 47),
                                                                      8),
 'dd8936d0d7bf0d4d042f0d47be1457a08dcdbe5c9a72bcae6ef623b7b6ae1591': ((157,),
                                                                      8),
 'f3f49613336319e4ae671f45ade59f550dd058d010c53bdea7fafdbb05f1d50b': ((92,), 8),
 'f79431ca0a0a0d6d62049af8c1dac37fece8b6e67fa593326e6e3016fa7fd17e': ((151,),
                                                                      8)}


def require(ok, message):
    if not ok:
        raise FormatError(message)


def parse(data):
    digest = sha256(data)
    if digest not in OVERLAYS:
        return omf.parse(data)
    offsets, pop = OVERLAYS[digest]
    module = dict(sha256=digest, records=[], names=[], segments=[], groups=[],
                  externals=[], publics=[], fixups=[], comments=[], commons=[],
                  backpatches=[], aliases=[])
    code = bytearray()
    overlaps = []
    kinds = []
    for pos, kind, body, checksum in omf.records(data):
        require(kind in omf.RECORDS, 'unknown SDK record')
        module['records'].append(dict(offset=pos, type=omf.RECORDS[kind],
                                      length=len(body)+1, checksum=checksum))
        kinds.append(kind)
        r = Reader(body)
        if kind == 0x80:
            module['name'] = r.name()
        elif kind == 0x88:
            module['comments'].append(dict(attribute=r.u8(), **{'class': r.u8()},
                                          data_hex=r.take(len(body)-2).hex()))
        elif kind == 0x96:
            while r.pos < len(body):
                module['names'].append(r.name())
            require(module['names'] == ['', 'DGROUP', 'DATA', 'CODE', '_DATA', '_TEXT'], 'SDK names')
        elif kind == 0x98:
            acbp, size = r.u8(), r.u16()
            index = len(module['segments']) + 1
            names = (r.index(), r.index(), r.index())
            require(acbp == 0x48 and ((index == 1 and size and names == (6,4,1)) or
                    (index == 2 and not size and names == (5,3,1))), 'unexpected SDK segment')
            module['segments'].append(dict(index=index, acbp=acbp, alignment=acbp >> 5,
                combine=(acbp >> 2) & 7, length=size, name=module['names'][names[0]-1],
                **{'class': module['names'][names[1]-1]}, overlay='', absolute_frame=None,
                absolute_offset=None, data_hex='', initialized_ranges=[]))
        elif kind == 0x9a:
            require(r.take(3) == b'\x02\xff\x02', 'SDK DGROUP')
            module['groups'].append(dict(index=1, name='DGROUP', segments=[2]))
        elif kind == 0x8c:
            module['externals'].append(dict(name=r.name(), type_index=r.index(), local=False))
        elif kind == 0x90:
            require((r.index(), r.index()) == (0,1), 'SDK public segment')
            while r.pos < len(body):
                pub = dict(name=r.name(), offset=r.u16(), type_index=r.index(),
                           segment=1, group=0, frame=None, local=False)
                require(pub['offset'] < module['segments'][0]['length'], 'SDK public bounds')
                module['publics'].append(pub)
        elif kind == 0xa0:
            require(r.index() == 1, 'SDK LEDATA segment')
            offset = r.u16()
            payload = r.take(len(body)-r.pos)
            if code:
                require(offset == len(code)-1 and code[-1] == 0xcb
                        and payload[:3] == bytes((0xca,pop,0))
                        and all(f['offset']+f['width'] <= offset for f in module['fixups']),
                        'invalid SDK return overlap')
                overlaps.append(offset)
            require(offset <= len(code) and offset+len(payload) <= module['segments'][0]['length'],
                    'SDK LEDATA bounds')
            code[offset:] = payload
        elif kind == 0x9c:
            # hdiff and almul: one explicit 16-bit external word reference.
            require(kinds[-2] == 0xa0 and not overlaps and len(module['externals']) == 1
                    and body in (b'\xc4\x0f\x26\x01\x01', b'\x84\x14\x06\x01\x01'),
                    'unknown SDK fixup')
            first, offset, methods, frame, target = r.take(5)
            require(offset+2 <= len(code), 'SDK fixup bounds')
            module['fixups'].append(dict(segment=1, offset=offset, location_type=1,
                width=2, self_relative=not bool(first & 64), frame_method=methods >> 4,
                frame_index=frame, target_method=methods & 3, target_index=target,
                displacement=0, target=dict(kind='external', name=module['externals'][0]['name'])))
        elif kind == 0x8a:
            require(r.u8() == 0, 'unexpected SDK MODEND')
        else:
            raise FormatError('unsupported SDK helper record')
        require(r.pos == len(body), 'unconsumed SDK record')
    expected = [0x80,0x88,0x96,0x98,0x98,0x9a]
    if module['externals']:
        expected.append(0x8c)
    expected += [0x90,0x88,0xa0] + ([0x9c] if module['externals'] else []) + [0xa0]*len(offsets) + [0x8a]
    require(kinds == expected and tuple(overlaps) == offsets and
            len(code) == module['segments'][0]['length'] and len(code) == offsets[-1]+3,
            'unexpected SDK return layout')
    module['segments'][0].update(data_hex=code.hex(), initialized_ranges=[[0,len(code)]])
    return module
