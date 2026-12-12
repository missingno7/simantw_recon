"""Recovery admission checks in addition to complete OMF relocation comparison.

A matching member prefix is not proof of the requested function. Promotion must
cover each requested public's independently established original extent.
"""
from common import FormatError, ROOT, read_json
from matcher import unique_symbol
from cfg_solver import solve
from library_match import compare_member

GOOD={'CONFIRMED_MEMBER','STRONGLY_SUPPORTED_MEMBER'}

# Reviewed MASM members. LINK /PACKCODE puts these logical CODE segments
# inside physical 4 (_TEXT). Only the exact OMF inputs qualify. Their
# public anchors, extents, contributions and fixups still have to match.
_PACKED_GRAPHICS = {
    '41ffa790fee00940c4b520cac41ebab2de9136095898f59358774e2d7e9611cd': 'MAP_TEXT',  # ColorMap
    '349561305b6ad74819476b43b4c8250be05540b4cd64c452446e3511961ee60f': 'MAP_TEXT',  # Scroll
    '9251d802ce7309af0b551899b27ae647d2f799d4a9d0970529547d38b211cd29': 'PLOT_TEXT',  # BalloonMasks
    '86e57506d7ff7bc70a6c049256192d919382f95d62a9a32851b379e59b170f7c': 'PLOT_TEXT',  # Lines
    'e460555a7c996ed81c739b90a1dc49644ec1b03d994b6056263c0ec2a5b88f03': 'PLOT_TEXT',  # Swap
    '290ed78a7b24fc7f640190dd760c2848a2c08ddbd4647433a39b4e0e381949b7': 'UTILITY',  # NetBios
}


def _packed_graphics(module, seg, target):
    return (target.get('segment') == 4 and target.get('code_segment') == '_TEXT'
            and seg.get('class') == 'CODE' and seg.get('combine') == 2
            and seg.get('alignment') == 2 and seg.get('name') in ('MAP_TEXT', 'PLOT_TEXT', 'UTILITY')
            and _PACKED_GRAPHICS.get(module.get('sha256')) == seg['name'])


def _packed_zi(module, seg, target):
    from compiler_profiles import PACKED_ZI
    reviewed = PACKED_ZI.get(module.get('sha256'))
    return (reviewed is not None and 'codeview' in module
            and seg.get('class') == 'CODE' and seg.get('acbp') == 0x48
            and (target.get('segment'), target.get('code_segment'), seg.get('name')) == reviewed[1:])


def check_coverage(module, symbols, targets, scaffold=False):
    # A scaffolded unit compiles later runs of claimed members into RUNk_TEXT;
    # their placement is still fixed by the MAPSYM anchors of every public.
    import re
    for name,target in targets.items():
        segment,offset=unique_symbol(symbols,name)
        if (segment,offset)!=(target['segment'],target['offset']):raise FormatError('recipe address differs from MAPSYM: '+name)
        if target.get('extent_status')!='CONFIRMED' or not isinstance(target.get('size'),int) or target['size']<=0:raise FormatError('unreviewed or invalid extent: '+name)
        pubs=[p for p in module['publics'] if p['name']==name]
        if len(pubs)!=1 or not 1<=pubs[0]['segment']<=len(module['segments']):raise FormatError('requested public missing/ambiguous: '+name)
        pub=pubs[0];seg=module['segments'][pub['segment']-1]
        if seg['class']!='CODE' or not (seg['name']==target['code_segment'] or _packed_graphics(module,seg,target) or _packed_zi(module,seg,target) or (scaffold and re.fullmatch(r'RUN\d+_TEXT',seg['name']))):raise FormatError('wrong code group: '+name)
        begin=pub['offset'];end=begin+target['size']
        if end>seg['length'] or not any(a<=begin and end<=b for a,b in seg['initialized_ranges']):raise FormatError('incomplete requested function coverage: '+name)

def check_member(module, raw, image, symbols, imports, targets, scaffold=False):
    check_coverage(module,symbols,targets,scaffold)
    result=compare_member(module,raw,image,symbols,imports)
    if not result or result['result'] not in GOOD:raise FormatError('complete member comparison failed: '+str(result and result.get('issues')))
    return result


REVIEWED_EXTENTS = ROOT / 'layout/extent-review.json'


def reviewed_extent(name, code, offset, upper):
    """A supervisor-reviewed span for an original the CFG solver cannot close.

    Accepted only when the reviewed size reaches the next MAPSYM entry (or the
    segment end) up to at most one zero alignment byte, so the span has no other
    possible owner. The candidate must then cover exactly the same span, and the
    complete member comparison and the cross-entry branch check still apply.
    """
    if not REVIEWED_EXTENTS.is_file():
        return None
    entry = read_json(REVIEWED_EXTENTS)['symbols'].get(name)
    if not entry:
        return None
    size = entry['size']
    padding = code[offset + size:upper]
    if not isinstance(size, int) or size <= 0 or offset + size > upper or len(padding) > 1 or any(padding):
        raise FormatError('reviewed extent for %s does not reach the next entry: %s bytes of %d' % (name, size, upper - offset))
    return dict(size=size, end=offset + size, status='REVIEWED', evidence=entry['evidence'])

def admission_targets(module,raw,image,symbols,names,scaffold=False):
    """Derive bounded promotion scopes only for closed original AND candidate CFGs.

    This does not claim a historical filename or uniquely prove TU boundaries.
    Unknown jump tables/shared tails are reserved for explicit expert evidence.
    """
    targets={}
    for name in names:
        segment,offset=unique_symbol(symbols,name);original_segment=symbols['segments'][segment-1]
        ns=image['segments'][segment-1];code=raw[ns['file_offset']:ns['file_offset']+ns['logical_size']]
        entries=[p['offset'] for p in original_segment['symbols']]
        if entries.count(offset)!=1:raise FormatError('overlapping/alias entry needs expert review: '+name)
        upper=min([p for p in entries if p>offset]+[len(code)])
        original=solve(code,offset,upper,entries,ns['relocations'],segment)
        review=None
        if original['end'] is None or original['status']!='PROBABLE':
            review=reviewed_extent(name,code,offset,upper)
            if not review:raise FormatError('original CFG needs expert extent review: '+name)
            original=review
        pubs=[p for p in module['publics'] if p['name']==name]
        if len(pubs)!=1 or not pubs[0]['segment']:raise FormatError('requested candidate public missing: '+name)
        pub=pubs[0];ss=module['segments'][pub['segment']-1];candidate=bytes.fromhex(ss['data_hex'])
        next_public=min([p['offset'] for p in module['publics'] if p['segment']==pub['segment'] and p['offset']>pub['offset']]+[len(candidate)])
        if review:
            # The candidate must occupy exactly the reviewed span up to its next public.
            span=next_public-pub['offset']
            if span not in (review['size'],review['size']+1) or any(candidate[pub['offset']+review['size']:next_public]):
                raise FormatError('candidate does not cover exactly the reviewed extent: '+name)
            evidence='Reviewed span extent (layout/extent-review.json: %s), candidate covering the same span and exact complete-member comparison'%review['evidence']
        else:
            ce=solve(candidate,pub['offset'],next_public)
            if ce['end'] is None or ce['status']!='PROBABLE' or ce['size']!=original['size']:raise FormatError('candidate CFG does not cover full original function: '+name)
            evidence='Closed original and candidate recursive CFGs, explicit NOP gaps, full initialized coverage and exact complete-member comparison'
        targets[name]=dict(segment=segment,offset=offset,size=original['size'],code_segment=original_segment['name'],extent_status='CONFIRMED',
                           extent_evidence=evidence,comparison='member',historical_filename=None,proof='BYTE_MATCHED_RECONSTRUCTION')
    check_coverage(module,symbols,targets,scaffold)
    # Recompute cross-entry branch evidence from the original; a closed local
    # graph alone cannot establish that a tail has a single owner.
    for source_segment in symbols['segments']:
        ns=image['segments'][source_segment['number']-1]
        if ns['kind']!='CODE':continue
        code=raw[ns['file_offset']:ns['file_offset']+ns['logical_size']]
        entries=sorted({p['offset'] for p in source_segment['symbols']})
        for index,start in enumerate(entries):
            graph=solve(code,start,entries[index+1] if index+1<len(entries) else len(code),entries,ns['relocations'],source_segment['number'])
            for edge in graph['edges']:
                if edge.get('source') is None:continue
                for name,target in targets.items():
                    dest_segment=edge.get('target_segment',source_segment['number'])
                    if dest_segment==target['segment'] and target['offset']<=edge['target']<target['offset']+target['size'] and (source_segment['number'],start)!=(target['segment'],target['offset']):
                        raise FormatError('incoming cross-entry branch requires expert TU/extent review: '+name)
    return targets


# DGROUP words that belong to code objects or to the linker, never to a data module:
# the compiler-generated CONST selector pools, and BSS the linker zero-fills.
DGROUP = 10
POOL_REGION = (0xBE6E, 0xC6E0)


def data_targets(module, raw, image, symbols, names):
    """Scopes for a data-only object: each public spans to the next public or the contribution end.

    Every byte of every contribution must be initialized and compared; no other
    original public may lie inside a claimed span; code, BSS, the selector pools
    and the linker-allocated BSS region are refused.
    """
    absolute = {p['name']: p['offset'] for p in symbols['absolute_symbols']}
    def symbol_offset(name):
        try:
            return unique_symbol(symbols, name)[1]
        except FormatError:
            return absolute.get(name)
    edata, end = symbol_offset('_edata'), symbol_offset('_end')
    targets = {}
    for name in names:
        segment, offset = unique_symbol(symbols, name)
        if image['segments'][segment - 1]['kind'] != 'DATA':
            raise FormatError('not a data-segment symbol: ' + name)
        pubs = [p for p in module['publics'] if p['name'] == name]
        if len(pubs) != 1 or not 1 <= pubs[0]['segment'] <= len(module['segments']):
            raise FormatError('requested public missing/ambiguous: ' + name)
        pub = pubs[0]; seg = module['segments'][pub['segment'] - 1]
        if seg['class'] in ('CODE', 'BSS') or seg['name'] == '_BSS':
            raise FormatError('data lane admits initialized data only: ' + name)
        stop = min([p['offset'] for p in module['publics'] if p['segment'] == pub['segment'] and p['offset'] > pub['offset']] + [seg['length']])
        size = stop - pub['offset']
        if size <= 0 or not any(a <= pub['offset'] and stop <= b for a, b in seg['initialized_ranges']):
            raise FormatError('incomplete initialized data coverage: ' + name)
        inside = [x['name'] for x in symbols['segments'][segment - 1]['symbols'] if offset < x['offset'] < offset + size]
        if inside:
            raise FormatError('%s would swallow original public(s) %s' % (name, ', '.join(inside[:4])))
        if segment == DGROUP:
            if offset < POOL_REGION[1] and offset + size > POOL_REGION[0]:
                raise FormatError('selector-pool words belong to code objects: ' + name)
            if edata is not None and end is not None and offset < end and offset + size > edata:
                raise FormatError('BSS region is linker-allocated: ' + name)
        targets[name] = dict(segment=segment, offset=offset, size=size, data_segment=symbols['segments'][segment - 1]['name'], kind='DATA',
                             extent_status='CONFIRMED', comparison='data_member', historical_filename=None, proof='BYTE_MATCHED_DATA_RECONSTRUCTION',
                             extent_evidence='MAPSYM anchor, span to the next public of the object, fully initialized and compared')
    return targets


def check_data_member(module, raw, image, symbols, imports, targets):
    """Complete data-only member: every contribution initialized, placed and compared, fixups included."""
    for name, target in targets.items():
        if unique_symbol(symbols, name) != (target['segment'], target['offset']):
            raise FormatError('recipe address differs from MAPSYM: ' + name)
    if any(s['class'] == 'CODE' and s['length'] for s in module['segments']):
        raise FormatError('data member carries code')
    publics = {p['name'] for p in module['publics'] if p['segment']}
    if publics != set(targets):
        raise FormatError('data member publics differ from its targets')
    result = compare_member(module, raw, image, symbols, imports, allow_data=True)
    if not result or result['result'] not in GOOD:
        raise FormatError('complete member comparison failed: ' + str(result and result.get('issues')))
    for c in result['contributions']:
        if c['initialized_ranges'] != [[0, c['length']]] and c['initialized_ranges'] != [(0, c['length'])]:
            raise FormatError('data contribution %s is not fully initialized' % c['segment'])
    return result
