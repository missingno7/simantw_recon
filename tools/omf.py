"""Strict 16-bit OMF module reader, including threaded FIXUPP semantics.

Unsupported records fail closed. No matching claim is made from an incomplete parse.
LIDATA is expanded, but FIXUPP referring to iterated encoding is rejected for now.
"""
from common import Reader, FormatError, sha256

RECORDS={0x80:'THEADR',0x82:'LHEADR',0x88:'COMENT',0x8a:'MODEND',0x8c:'EXTDEF',
         0x90:'PUBDEF',0x94:'LINNUM',0x96:'LNAMES',0x98:'SEGDEF',0x9a:'GRPDEF',
         0x9c:'FIXUPP',0xa0:'LEDATA',0xa2:'LIDATA',0xb0:'COMDEF',0xb4:'LEXTDEF',
         0xb6:'LPUBDEF',0xb8:'LCOMDEF',0xa1:'LEDATA32',0x99:'SEGDEF32',0xb2:'BAKPAT',0xc6:'ALIAS'}
WIDTHS={0:1,1:2,2:2,3:4,4:1,5:2,9:4,11:6,13:4}

def records(data):
    r=Reader(data)
    while r.pos<len(data):
        start=r.pos; kind=r.u8(); length=r.u16()
        if not length: raise FormatError('zero OMF record length')
        payload=r.take(length)
        # OMF explicitly permits a zero checksum byte to mean unchecked.
        if payload[-1] and sum(data[start:r.pos])&255: raise FormatError(f'OMF checksum at {start:#x}')
        yield start,kind,payload[:-1],payload[-1]

CV_NAMES = {'$$TYPES': 'DEBTYP', '$$SYMBOLS': 'DEBSYM'}


def _cv_check(ok, message):
    if not ok:
        raise FormatError('CodeView: ' + message)


def _cv_write(section, buf, mask, offset, payload, repairs):
    """C3 backfills the length, prolog and epilog in a previously emitted PROC16."""
    end = offset + len(payload)
    _cv_check(payload and end <= len(buf), 'empty or out-of-range LEDATA32')
    if not any(mask[offset:end]):
        return
    stop = offset + int.from_bytes(payload[:2], 'little') + 2
    _cv_check(section['name'] == '$$SYMBOLS' and all(mask[offset:stop]) and not any(mask[stop:end])
              and offset not in repairs and stop-offset >= 30
              and int.from_bytes(payload[:2], 'little') + 2 <= len(payload)
              and payload[2:4] in (b'\x04\x01', b'\x05\x01')
              and buf[offset:offset+16] == payload[:16] and buf[offset+22:stop] == payload[22:stop-offset],
              'invalid procedure rewrite')
    repairs[offset] = dict(offset=offset, size=stop-offset, prior=buf[offset+16:offset+22].hex(),
                           final=payload[16:22].hex())


def _cv_finish(module, ids, repairs, blocks):
    """Split nonloadable metadata only after resolving and checking all original indices."""
    secs = [s for s in module['segments'] if s['index'] in ids]
    _cv_check(len(secs) == 2 and {s['name'] for s in secs} == set(CV_NAMES), 'incomplete pair')
    _cv_check(module.get('modend_hex') == '00', 'unexpected entry point')
    _cv_check([c for c in module['comments'] if c['class'] == 0xa1] ==
              [dict(attribute=0, **{'class': 0xa1}, data_hex='014356')], 'missing CV comment')
    _cv_check(not any(ids.intersection(g['segments']) for g in module['groups'])
              and not any(p['segment'] in ids for p in module['publics'] + module['backpatches']),
              'debug segment is visible')
    for line in module.get('line_numbers', []):
        i = line['segment']
        _cv_check(1 <= i <= len(module['segments']) and not line['group'], 'LINNUM base')
        s = module['segments'][i-1]
        _cv_check(s['class'] == 'CODE' and line['rows'] and
                  all(off < s['length'] for _, off in line['rows']), 'LINNUM outside code')
    debug, runtime = [], []
    for f in module['fixups']:
        _cv_check(all(f[k+'_method'] != 0 or f[k+'_index'] not in ids for k in ('frame','target')),
                  'reference into debug data')
        (debug if f['segment'] in ids else runtime).append(f)
    summary = dict(sections=[], fixups=len(debug), repairs=list(repairs.values()),
                   lines=sum(len(r['rows']) for r in module.get('line_numbers', [])),
                   comments=module['comments'])
    slots, procs = set(), set()
    summary['block_patches'] = sorted(blocks.items())
    block_ends = {}
    procedure = None
    for s in secs:
        raw = bytes.fromhex(s['data_hex'])
        _cv_check(s['initialized_ranges'] == [[0, len(raw)]] and raw[:4] == b'\x01\0\0\0',
                  'coverage or signature')
        r = Reader(raw, 4)
        counts = {}
        while r.pos < len(raw):
            off = r.pos
            size = r.u16()
            _cv_check(size >= 2, 'empty subsection record')
            rec = r.take(size)
            tag = int.from_bytes(rec[:2], 'little')
            key = '%04X' % tag
            counts[key] = counts.get(key, 0) + 1
            if s['name'] == '$$SYMBOLS':
                if tag in (0x104, 0x105):
                    _cv_check(size >= 28 and rec[27]+28 == size, 'procedure name length')
                    spans = Reader(rec, 14)
                    length, start, end = spans.unpack('HHH')
                    _cv_check(start <= end <= length and off in repairs
                              and repairs[off]['size'] == size+2, 'procedure extent')
                    procedure = (rec[28:].decode('latin1'), length, off+22)
                    procs.add(off)
                    slots.add((s['index'], off+22))
                elif tag in (0x101, 0x102, 0x109):
                    _cv_check(size >= 6, 'truncated symbol address')
                    slots.add((s['index'], off+4))
                elif tag in (0x107, 0x108):
                    _cv_check(size >= 16, 'truncated block')
                    if off+12 in blocks:
                        length, start = Reader(rec,10).unpack('HH')
                        _cv_check(tag==0x107 and blocks.pop(off+12)==length, 'wrong block field')
                        _cv_check(procedure and start+length<=procedure[1], 'block exceeds procedure')
                        block_ends[s['index'],off+14]=procedure
                    slots.add((s['index'], off+14))
                elif tag not in (1, 2, 3, 4, 5, 6, 9, 0x100, 0x103, 0x10b):
                    raise FormatError('unsupported CodeView symbol ' + key)
        _cv_check(counts or (s['name']=='$$TYPES' and len(raw)==4
                          and not any(t['class']=='CODE' and t['length'] for t in module['segments'])
                          and (module['publics'] or module['commons'])
                          and all(p['type_index']<0x1000 for p in module['publics']+module['commons'])),
                  'missing records')
        summary['sections'].append(dict(name=s['name'], index=s['index'], bytes=len(raw),
                                        sha256=sha256(raw), records=counts))
    _cv_check(not blocks,'patch outside lexical block')
    _cv_check(procs == repairs.keys(), 'rewrite outside procedure')
    for f in debug:
        site = f['segment'], f['offset']
        _cv_check(site in slots and f['location_type'] == 3 and not f['self_relative']
                  and f['target_method'] in (0, 2) and f['frame_method'] in (1, 5),
                  'invalid symbol address fixup')
        if site in block_ends:
            _, _, parent = block_ends[site]
            owners = [p for p in debug if p['segment']==site[0] and p['offset']==parent]
            _cv_check(len(owners)==1 and f['target_method']==2 and not f['displacement']
                      and f['target']==owners[0]['target']
                      and any(p['name']==f['target']['name'] and p['segment']
                              and module['segments'][p['segment']-1]['class']=='CODE'
                              for p in module['publics']), 'invalid lexical block extent')
        slots.remove(site)
    _cv_check(not slots, 'missing symbol fixup')
    module.update(debug_sections=secs, debug_fixups=debug, fixups=runtime, codeview=summary)
    for s in secs:
        module['segments'][s['index']-1] = dict(s, length=0, data_hex='', initialized_ranges=[])


# MSC 6 /Zi emits an older 16-bit stream. Only the reviewed Pack recipe
# may use these record forms. Never infer an exemption from a section name.
PACK6 = '0451b379787502b48fbcd20e6f9476d90fc33df3433325cd42411d029f5197c3'


def _pack_update(section,buf,mask,start,payload,repairs):
    end=start+len(payload)
    _cv_check(len(payload)>0 and end<=len(buf),'bad Pack data extent')
    if not any(mask[start:end]):
        return
    n=payload[0]+1
    _cv_check(section['name']=='$$SYMBOLS' and 16<=n<=len(payload)
              and payload[1]==1 and all(mask[start:start+n]) and not any(mask[start+n:end])
              and buf[start:start+6]==payload[:6] and buf[start+12:start+n]==payload[12:n]
              and start not in repairs,'invalid Pack procedure field update')
    repairs[start]=dict(offset=start,prior=buf[start+6:start+12].hex(),final=payload[6:12].hex())


def _pack_finish(m,ids,repairs):
    _cv_check(ids=={5,6} and m['sha256']==PACK6 and m['modend_hex']=='00'
              and not any(ids.intersection(g['segments']) for g in m['groups'])
              and not any(p['segment'] in ids for p in m['publics']+m['backpatches']),
              'invalid Pack debug ownership')
    _cv_check(all(row['segment']==1 and not row['group'] and row['rows']
                  and all(p<m['segments'][0]['length'] for _,p in row['rows'])
                  for row in m.get('line_numbers',[])), 'Pack line base')
    debug=[]
    for f in m['fixups']:
        _cv_check(all(f[k+'_method']!=0 or f[k+'_index'] not in ids for k in ('target','frame')),
                  'dependency on Pack debug data')
        if f['segment'] in ids:
            debug.append(f)
    sections=[]
    procs=set()
    for s in m['segments'][4:]:
        data=bytes.fromhex(s['data_hex'])
        _cv_check(s['initialized_ranges']==[[0,len(data)]], 'incomplete Pack debug section')
        r=Reader(data)
        count=0
        while r.pos<len(data):
            at=r.pos
            if s['name']=='$$TYPES':
                _cv_check(r.u8()==1 and r.take(r.u16()),'bad Pack type record')
            else:
                rec=r.take(r.u8())
                _cv_check(rec and rec[0] in (1,2,4,5,13,17),'unknown Pack symbol')
                if rec[0]==1:
                    n,begin,end=Reader(rec,5).unpack('HHH')
                    _cv_check(0<=begin<=end<=n and at in repairs and rec[14]+15==len(rec),
                              'invalid Pack procedure')
                    procs.add(at)
            count+=1
        sections.append(dict(name=s['name'],records=count,sha256=sha256(data)))
    _cv_check(procs==repairs.keys() and len(procs)==12 and all(f['segment']==5 for f in debug),
              'unmatched Pack update')
    m.update(debug_sections=m['segments'][4:],debug_fixups=debug,
             codeview=dict(format='MSC6',sections=sections,fixups=len(debug),repairs=list(repairs.values()),
                           comments=m['comments'],lines=sum(len(x['rows']) for x in m.get('line_numbers',[]))))
    m['fixups']=[f for f in m['fixups'] if f['segment'] not in ids]
    m['segments']=m['segments'][:4]


def parse(data):
    pack=sha256(data)==PACK6
    cv=set(); repairs={}; blocks={}
    out={'sha256':sha256(data),'name':None,'records':[],'names':[],'segments':[],
         'groups':[],'externals':[],'publics':[],'fixups':[],'comments':[],'commons':[],'backpatches':[],'aliases':[]}
    buffers={}; initialized={}; threads=[{},{}]; last=None; ended=False
    def lookup(items,i,what):
        if not 1<=i<=len(items): raise FormatError(f'invalid OMF {what} index {i}')
        return items[i-1]
    def name(i): return lookup(out['names'],i,'name')
    def datum(r,method,is_frame):
        if method in (0,1,2): return r.index()
        if method==3: return r.u16()
        if is_frame and method in (4,5): return None
        raise FormatError(f'unsupported OMF reference method {method}')
    def expand(r,depth=0):
        if depth>32: raise FormatError('LIDATA nesting limit')
        repeat,blocks=r.unpack('HH')
        content=b''.join(expand(r,depth+1) for _ in range(blocks)) if blocks else r.take(r.u8())
        if len(content)*repeat>65536: raise FormatError('LIDATA expansion exceeds segment')
        return content*repeat
    for pos,kind,body,checksum in records(data):
        if ended: raise FormatError('trailing records after MODEND')
        if kind not in RECORDS: raise FormatError(f'unsupported OMF record {kind:#x} at {pos:#x}')
        r=Reader(body)
        out['records'].append({'offset':pos,'type':RECORDS[kind],'length':len(body)+1,'checksum':checksum})
        if kind in (0x80,0x82):
            if out['name'] is not None: raise FormatError('multiple modules')
            out['name']=r.name()
        elif kind==0x88:
            out['comments'].append({'attribute':r.u8(),'class':r.u8(),'data_hex':r.take(len(body)-2).hex()})
        elif kind==0x96:
            while r.pos<len(body): out['names'].append(r.name())
        elif kind in (0x98,0x99):
            acbp=r.u8(); align=acbp>>5; frame=offset=None
            if not align: frame=r.u16(); offset=r.u8()
            size=r.u32() if kind==0x99 else r.u16()
            if acbp&2:
                if size: raise FormatError('big segment has nonzero length')
                size=65536
            if size>65536:raise FormatError('OMF segment exceeds 16-bit range')
            s={'index':len(out['segments'])+1,'acbp':acbp,'alignment':align,'combine':(acbp>>2)&7,
               'length':size,'name':name(r.index()),'class':name(r.index()),'overlay':name(r.index()),
               'absolute_frame':frame,'absolute_offset':offset}
            if s['name'] in CV_NAMES or s['class'] in CV_NAMES.values() or (acbp&1 and size):
                _cv_check(((kind==0x99 and acbp==0x21) or (pack and kind==0x98 and acbp==0x20)) and size and not s['overlay']
                          and CV_NAMES.get(s['name'])==s['class'], 'unsupported USE32 or debug SEGDEF')
                cv.add(s['index'])
            out['segments'].append(s); buffers[s['index']]=bytearray(size);initialized[s['index']]=bytearray(size)
        elif kind==0x9a:
            g={'index':len(out['groups'])+1,'name':name(r.index()),'segments':[]}
            while r.pos<len(body):
                if r.u8()!=255: raise FormatError('unsupported GRPDEF component')
                i=r.index();lookup(out['segments'],i,'segment');g['segments'].append(i)
            out['groups'].append(g)
        elif kind in (0x8c,0xb4):
            while r.pos<len(body): out['externals'].append({'name':r.name(),'type_index':r.index(),'local':kind==0xb4})
        elif kind in (0x90,0xb6):
            group=r.index();seg=r.index();frame=r.u16() if not seg else None
            if seg: lookup(out['segments'],seg,'segment')
            if group:lookup(out['groups'],group,'group')
            while r.pos<len(body):
                p={'name':r.name(),'offset':r.u16(),'type_index':r.index(),'segment':seg,'group':group,'frame':frame,'local':kind==0xb6}
                if seg and p['offset']>out['segments'][seg-1]['length']: raise FormatError('public outside segment')
                out['publics'].append(p)
        elif kind in (0xb0,0xb8):
            def numeric():
                leaf=r.u8()
                if leaf<=128:return leaf
                if leaf in (129,132,136):return int.from_bytes(r.take({129:2,132:3,136:4}[leaf]),'little')
                raise FormatError('unsupported communal size')
            while r.pos<len(body):
                c={'name':r.name(),'type_index':r.index(),'kind':r.u8(),'local':kind==0xb8}
                if c['kind']==0x61: c['count']=numeric();c['element_size']=numeric()
                elif c['kind']==0x62:c['count']=1;c['element_size']=numeric()
                else:raise FormatError('unsupported communal kind')
                out['commons'].append(c);out['externals'].append(c)
        elif kind in (0xa0,0xa1,0xa2):
            seg=r.index();offset=r.u32() if kind==0xa1 else r.u16()
            section=lookup(out['segments'],seg,'segment')
            # MSC 7.00 sometimes patches a lexical block length with a
            # two-byte LEDATA16. Verify the exact field again after framing.
            short = not pack and kind==0xa0 and section['name']=='$$SYMBOLS'
            if pack and seg in cv:
                _cv_check(kind==0xa0,'bad Pack LEDATA width')
            elif short:
                _cv_check(len(body)-r.pos==2 and offset>=12 and offset+2<=section['length']
                          and all(initialized[seg][offset:offset+2])
                          and not any(buffers[seg][offset:offset+2]) and offset not in blocks
                          and any(body[r.pos:]), 'invalid block patch')
                blocks[offset]=int.from_bytes(body[r.pos:],'little')
            else:
                _cv_check((seg in cv)==(kind==0xa1), 'wrong data record width')
            if kind in (0xa0,0xa1):payload=r.take(len(body)-r.pos)
            else:
                chunks=[]
                while r.pos<len(body):chunks.append(expand(r))
                payload=b''.join(chunks)
            if offset+len(payload)>len(buffers[seg]): raise FormatError('OMF data exceeds segment')
            if pack and seg in cv:_pack_update(section,buffers[seg],initialized[seg],offset,payload,repairs)
            elif kind==0xa1:_cv_write(section,buffers[seg],initialized[seg],offset,payload,repairs)
            elif not short and any(initialized[seg][offset:offset+len(payload)]):raise FormatError('overlapping OMF data')
            buffers[seg][offset:offset+len(payload)]=payload
            initialized[seg][offset:offset+len(payload)]=b'\1'*len(payload)
            last=None if short else (seg,offset,len(payload),kind)
        elif kind==0x9c:
            while r.pos<len(body):
                first=r.u8()
                if not first&128:
                    is_frame=(first>>6)&1;method=(first>>2)&7;slot=first&3
                    if not is_frame:method &= 3
                    threads[is_frame][slot]=(method,datum(r,method,is_frame))
                    continue
                if last is None or last[3] not in (0xa0,0xa1):raise FormatError('FIXUPP requires preceding LEDATA; iterated fixups unsupported')
                locat=(first<<8)|r.u8(); loc=(locat>>10)&15;offset=locat&1023
                if loc not in WIDTHS:raise FormatError('unknown OMF fixup location')
                fd=r.u8();fm=(fd>>4)&7;tm=fd&3
                if fd&128:
                    if fm&3 not in threads[1]:raise FormatError('undefined frame thread')
                    frame=threads[1][fm&3]
                else:frame=(fm,datum(r,fm,True))
                if fd&8:
                    if tm not in threads[0]:raise FormatError('undefined target thread')
                    target=threads[0][tm]
                else:target=(tm,datum(r,tm,False))
                displacement=0 if fd&4 else r.u16()
                if offset+WIDTHS[loc]>last[2]:raise FormatError('fixup outside preceding LEDATA')
                out['fixups'].append({'segment':last[0],'offset':last[1]+offset,'location_type':loc,'width':WIDTHS[loc],
                    'self_relative':not bool(first&64),'frame_method':frame[0],'frame_index':frame[1],
                    'target_method':target[0],'target_index':target[1],'displacement':displacement})
        elif kind==0x94:
            group=r.index();seg=r.index();rows=[]
            while r.pos<len(body):rows.append(r.unpack('HH'))
            out.setdefault('line_numbers',[]).append({'group':group,'segment':seg,'rows':rows})
        elif kind==0xb2:
            seg=r.index();lookup(out['segments'],seg,'segment');location=r.u8()
            if location not in (0,1,2):raise FormatError('unsupported BAKPAT location')
            while r.pos<len(body):out['backpatches'].append({'segment':seg,'width':1<<location,'offset':r.u16(),'value':r.u16()})
        elif kind==0xc6:
            while r.pos<len(body):out['aliases'].append({'alias':r.name(),'substitute':r.name()})
        elif kind==0x8a:
            out['modend_hex']=body.hex();r.take(len(body));ended=True
        if r.pos!=len(body):raise FormatError(f'unparsed bytes in {RECORDS[kind]}')
    if not ended or out['name'] is None:raise FormatError('incomplete OMF module')
    for b in out['backpatches']:
        buf=buffers[b['segment']];p=b['offset'];w=b['width']
        if p+w>len(buf) or not all(initialized[b['segment']][p:p+w]):raise FormatError('BAKPAT outside initialized data')
        if any(f['segment']==b['segment'] and max(p,f['offset'])<min(p+w,f['offset']+f['width']) for f in out['fixups']):raise FormatError('BAKPAT overlaps relocation')
        value=(int.from_bytes(buf[p:p+w],'little')+b['value'])&((1<<(w*8))-1)
        buf[p:p+w]=value.to_bytes(w,'little')
    for s in out['segments']:
        s['data_hex']=buffers[s['index']].hex()
        # Keep uninitialized holes distinguishable from emitted zeroes.
        runs=[];start=None
        for i,b in enumerate(initialized[s['index']]+b'\0'):
            if b and start is None:start=i
            if not b and start is not None:runs.append([start,i]);start=None
        s['initialized_ranges']=runs
    for f in out['fixups']:
        tm,ti=f['target_method'],f['target_index']
        if tm==0:t={'kind':'segment','name':lookup(out['segments'],ti,'target segment')['name']}
        elif tm==1:t={'kind':'group','name':lookup(out['groups'],ti,'target group')['name']}
        elif tm==2:t={'kind':'external','name':lookup(out['externals'],ti,'external')['name']}
        else:t={'kind':'absolute','frame':ti}
        f['target']=t
        fm,fi=f['frame_method'],f['frame_index']
        if fm in (0,1,2):lookup([out['segments'],out['groups'],out['externals']][fm],fi,'frame')
    if pack:_pack_finish(out,cv,repairs)
    elif cv:_cv_finish(out,cv,repairs,blocks)
    return out

def library_modules(data):
    """Yield raw OMF members of a page-aligned Microsoft library."""
    if data[0]!=0xf0:raise FormatError('not OMF library')
    page=Reader(data,1).u16()+3;pos=page
    while pos<len(data) and data[pos]!=0xf1:
        start=pos;r=Reader(data,pos)
        while True:
            kind=r.u8();length=r.u16();r.take(length)
            if kind in (0x8a,0x8b):break
        yield data[start:r.pos]
        pos=((r.pos+page-1)//page)*page
