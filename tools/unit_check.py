"""Check one whole C object without publishing or using the compiler service.

Only the complete member verdict is strict. Public rows are diagnostics.
Exit 0 for a matching member, 1 for a mismatch, 2 for an input/tool error.
"""
import sys
if __name__ == '__main__':
    sys.dont_write_bytecode = True

import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import time

import c2_emu
import c_source
import codegen_diff
import compiler
import compiler_profiles as profiles
import library_match
import mapsym
import ne
import omf
from common import ROOT, FormatError, fixture, read_json, recipes, sha256, write_json
from matcher import unique_symbol


def options(source, segment, profile, extra, symbols):
    group = next((s for s in symbols['segments'] if s['name'] == segment), None)
    logical = profile in ('unit', 'unit-zi', 'og', 'oi', 'ogi') and any(v[3]==segment for v in profiles.PACKED_ZI.values())
    if not (group or logical) or not re.fullmatch(r'\w+', segment, re.ASCII):
        raise FormatError('unknown segment ' + segment)
    if not profile:
        names = {p['name'] for p in group['symbols']}
        definitions = c_source.top_level_functions(source.decode('latin1'))
        cat = profiles.catalog()
        found = {profiles.resolve(name, cat)['name'] for f in definitions
                 for name in ('_' + f['name'], f['name'].upper()) if name in names}
        if len(found) != 1:
            raise FormatError('cannot infer one assigned profile from definitions, specify --profile')
        profile = found.pop()
    flags = profiles.profile_flags(profile, segment)
    for option in (extra if isinstance(extra, list) else [extra]):
        if not option or option in flags:
            continue
        if option == '/Oz':
            opt, = [f for f in flags if f.startswith('/O') and not f.startswith('/Ob')]
            if 'z' not in opt:
                flags[flags.index(opt)] = opt + 'z'
            continue
        if option.startswith('/Ob') and any(f.startswith('/Ob') for f in flags):
            raise FormatError('profile already specifies an inline level')
        flags.append(option)
    return profile, flags


def emulate(source, flags, logs=None):
    # Compatibility with the pre-inline catalogue. Only this process's C1
    # command changes, and only for the duration of this single compile.
    inline = [f for f in flags if f.startswith('/Ob')]
    if inline and not hasattr(c2_emu.CLFlags(['/Oelw']), 'inline_level'):
        from unittest.mock import patch
        original = c2_emu.CLFlags.c1

        def c1(*args):
            command = original(*args)
            if command.count('-Ob 1 ') != 1:
                raise FormatError('unexpected C1 inline option')
            return command.replace('-Ob 1 ', '-Ob ' + inline[0][-1] + ' ')

        with patch.object(c2_emu.CLFlags, 'c1', c1):
            result = c2_emu.compile_c(source, [f for f in flags if f not in inline])
    else:
        result = c2_emu.compile_c(source, flags)
    if not result.obj or any(result.rc.values()):
        raise FormatError(f'compiler failed {result.rc} {result.messages}')
    if result.messages.strip():
        print(result.messages.rstrip(), file=sys.stderr)
    if logs is not None:
        logs['c2_emu'] = result.messages
    return result.obj


# C2 restarts GetMyDis successfully. Match only the measured diagnostic,
# including its compiler location. Never ignore other internal errors.
RESTART = re.compile(r"(?m)^input\.c\(\d+\) : warning C4713: GetMyDis: INTERNAL COMPILER ERROR; restarting\r?\n"
                     r"[ \t]+\(compiler file '@\(#\)reg86\.c:1\.26', line 1022\)\r?$")


# One measured pair, in this order, with these exact compiler and source
# locations. A single restart or another occurrence is not this case.
BITMAP_RESTARTS = (('CopyBitmap2', 451), ('CopyMonoBitmap', 510))
BITMAP_LOG = ''.join(
    f"input.c({line}) : warning C4713: {name}: INTERNAL COMPILER ERROR; restarting\n"
    "\t\t(compiler file '@(#)grammar.c:1.147', line 155)\n"
    "\t\tContact Microsoft Product Support Services\n"
    for name, line in BITMAP_RESTARTS)


def checked_restarts(real, emulated):
    def extract(log):
        log = log.replace('\r\n', '\n')
        single = RESTART.search(log)
        if single:
            rest = RESTART.sub('', log, count=1)
            events = [('GetMyDis', int(re.search(r'\((\d+)\)', single[0])[1]), single[0])]
        elif '\n' + BITMAP_LOG in '\n' + log:
            rest = log.replace(BITMAP_LOG, '', 1)
            events = [(name, line, BITMAP_LOG) for name, line in BITMAP_RESTARTS]
        else:
            rest, events = log, []
        if re.search('error|ignor|C4713', rest, re.I):
            raise FormatError('compiler error or unexpected restart: ' + log)
        return events

    events = extract(real)
    if events != extract(emulated):
        raise FormatError('C4713 restart differs between compiler and emulation')
    return [dict(warning='C4713', function=name, source_line=line) for name, line, _ in events]


def authentic(source, flags, out, logs=None):
    """Private one-shot pilot runner. compiler.compile_source uses shared scratch."""
    if not all(re.fullmatch(r'/[A-Za-z0-9_]+', flag) for flag in flags):
        raise FormatError('unsafe compiler option')
    with tempfile.TemporaryDirectory(dir=out) as tmp:
        root = Path(tmp).resolve()
        work = root / 'work'
        work.mkdir()
        shutil.copytree(ROOT / 'toolchain/win31/WINDOWS', root / 'host/WINDOWS')
        shutil.copytree(ROOT / 'toolchain/msc700', root / 'msc')
        shutil.copyfile(ROOT / 'toolchain/CAPCL.COM', work / 'CAPCL.COM')
        (work / 'INPUT.C').write_bytes(source)
        (work / 'GO.BAT').write_text(
            '@echo off\nset PATH=T:\\BIN;C:\\WINDOWS\nset TMP=W:\\\nset TEMP=W:\\\nW:\n'
            f'CAPCL /c /FoOUTPUT.OBJ {" ".join(flags)} INPUT.C > JOB.LOG\n'
            'if errorlevel 1 goto failed\necho ok > DONE.TXT\ngoto end\n'
            ':failed\necho failed > FAIL.TXT\n:end\nexit\n', encoding='ascii')
        conf = root / 'RUN.CONF'
        conf.write_text(
            '[sdl]\noutput=surface\nshowmenu=false\n[mixer]\nnosound=true\n'
            '[dosbox]\nmemsize=128\nmachine=svga_s3\n[cpu]\ncore=normal\n'
            'cputype=486\ncycles=200000\n[autoexec]\n'
            f'mount c "{root / "host"}"\nmount t "{root / "msc"}"\nmount w "{work}"\n'
            'c:\nset PATH=C:\\WINDOWS;T:\\BIN\nC:\\WINDOWS\\WIN /3 W:\\GO.BAT\nexit\n')
        runner = ROOT / 'toolchain/dosbox-x/bin/x64/Release/dosbox-x.exe'
        cmd = [runner, '-conf', conf, '-fastlaunch', '-nogui', '-nomenu', '-noconsole']
        env = {k: v for k, v in os.environ.items() if k.upper() in ('SYSTEMROOT', 'WINDIR', 'COMSPEC')}
        env.update(SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy', TMP=tmp, TEMP=tmp,
                   APPDATA=tmp, LOCALAPPDATA=tmp, USERPROFILE=tmp, HOME=tmp)
        done, fail = work / 'DONE.TXT', work / 'FAIL.TXT'
        with subprocess.Popen(cmd, cwd=root, env=env, stdout=subprocess.DEVNULL,
                              stderr=subprocess.DEVNULL) as process:
            try:
                deadline = time.monotonic() + 65
                while process.poll() is None and not (done.exists() or fail.exists()):
                    if time.monotonic() >= deadline:
                        break
                    time.sleep(.1)
            finally:
                if process.poll() is None:
                    process.kill()
        log = (work / 'JOB.LOG').read_text(encoding='latin1') if (work / 'JOB.LOG').exists() else ''
        if fail.exists() or not done.exists() or done.read_bytes().strip() != b'ok' or not log:
            raise FormatError('DOSBox compile failed or incomplete: ' + log)
        events = checked_restarts(log, (logs or {}).get('c2_emu', ''))
        if logs is not None:
            logs['dosbox'] = log
            if events:
                logs['restarts'] = events
        return (work / 'OUTPUT.OBJ').read_bytes()


def diagnose(module, raw, image, symbols, comparison, admitted):
    rows = []
    contributions = {c['segment_index']: c for c in comparison.get('contributions', [])}
    known = {p['name'] for s in symbols['segments'] for p in s['symbols']}
    for pub in sorted(module['publics'], key=lambda p: (p['segment'], p['offset'])):
        index, name, begin = pub['segment'], pub['name'], pub['offset']
        if not index or module['segments'][index-1]['class'] != 'CODE':
            continue
        if pub.get('local') and name not in known:
            continue
        row = dict(name=name, admitted=name in admitted, offset=begin)
        rows.append(row)
        try:
            number, start = unique_symbol(symbols, name)
        except FormatError as exc:
            row.update(error=str(exc))
            continue
        diag = codegen_diff.diagnose(module, raw, image, symbols, name, comparison)
        target, candidate = diag['target_bytes'], diag['candidate_bytes']
        upper = min([p['offset'] for p in symbols['segments'][number-1]['symbols'] if p['offset'] > start]
                    + [image['segments'][number-1]['logical_size']])
        stop = min([p['offset'] for p in module['publics'] if p['segment'] == index and p['offset'] > begin]
                   + [module['segments'][index-1]['length']])
        c = contributions.get(index, {})
        differences = list(c.get('divergences', [])) + [f['offset'] for f in c.get('fixups', []) if not f['equal']]
        mismatch = any(begin <= pos < begin + candidate for pos in differences)
        first = next((dict(r, row=i) for i, r in enumerate(diag['aligned_asm'], 1) if r['differences']), None)
        row.update(address=f'{number:04X}:{start:04X}', target=target, candidate=candidate,
                   delta=candidate-target, span_delta=(stop-begin)-(upper-start),
                   matched=diag['opcode_matches'], total=diag['opcode_total'],
                   first=None if diag['exact_match'] else first, changed=mismatch or target != candidate)
    return rows


def report(module, symbols, segment):
    raw = fixture('SIMANTW.EXE')
    image = ne.parse(raw)
    imports = library_match.import_symbols(ROOT / 'toolchain/sdk300/WLIB/LIBW.LIB')
    try:
        comparison = library_match.compare_member(module, raw, image, symbols, imports)
    except FormatError as exc:
        comparison = dict(result='COMPARISON_ERROR', issues=[str(exc)])
    if not comparison:
        comparison = dict(result='UNPLACED', issues=['no unique MAPSYM anchors'])
    admitted = recipes()
    rows = diagnose(module, raw, image, symbols, comparison, admitted)
    names = {r['name'] for r in rows}
    peers = {p for name in names for p in (profiles.component_of(name) or {}).get('publics', [])}
    code = sum(s['length'] for s in module['segments'] if s['class'] == 'CODE' and s['name'] == segment)
    return dict(comparison=comparison, code_bytes=code, object_fixups=len(module['fixups']), rows=rows,
                missing_admitted=sorted((peers & admitted.keys()) - names))


def display(result):
    c, rows = result['comparison'], result['rows']
    print(result['profile'], *result['flags'], 'real=identical' if result['real'] else 'emulated')
    print('object sha256', result['object_sha256'])
    print(c['result'], 'code bytes', result['code_bytes'],
          'literal bytes', f"{c.get('literal_equal','-')}/{c.get('literal_compared','-')}",
          'fixups', f"{c.get('fixups_equal','-')}/{result['object_fixups']}")
    for issue in c['issues'][:4]:
        print(issue if len(issue) <= 180 else issue[:177] + '...')
    if c.get('scaffold_segments') or c.get('helper_stand_in_calls'):
        print('Member includes scaffold or helper stand-ins. They receive no credit.')
    for part in c.get('contributions', []):
        print(f"  {part['segment']} {part['original_segment']:04X}:{part['original_offset']:04X}"
              f" length {part['length']} bytes {part['literal_equal']}/{part['literal_compared']}"
              f" fixups {sum(f['equal'] for f in part['fixups'])}/{len(part['fixups'])}")
    print('MAPSYM    OMF  public (* admitted)        target cand delta  padD opcodes  first differing row')
    for r in rows:
        prefix = f"{r.get('address','?'):9} {r['offset']:04X} {'*' if r['admitted'] else ' '}{r['name']:25}"
        if 'error' in r:
            print(prefix, r['error'])
            continue
        f = r['first']
        diff = f"#{f['row']} {f['target'] or '-'} -> {f['candidate'] or '-'}" if f else '-'
        print(prefix, f"{r['target']:5} {r['candidate']:4} {r['delta']:+5} {r['span_delta']:+5}"
              f" {r['matched']:3}/{r['total']:<4} {diff}")
    print('Aligned opcodes', f"{sum(r.get('matched',0) for r in rows)}/{sum(r.get('total',0) for r in rows)}")
    print('Changed body sizes', ', '.join(f"{r['name']} {r['delta']:+}" for r in rows if r.get('delta')) or '-')
    print('Changed padded spans', ', '.join(f"{r['name']} {r['span_delta']:+}" for r in rows if r.get('span_delta')) or '-')
    print('Admitted changes (size or located mismatch)',
          ', '.join(r['name'] for r in rows if r['admitted'] and r.get('changed')) or '-')
    print('Missing admitted peers', ', '.join(result['missing_admitted']) or '-')
    if c['result'] not in profiles.GOOD:
        print('Other admitted alignment differences (diagnostic only)',
              ', '.join(r['name'] for r in rows if r['admitted'] and r.get('first') and not r['changed']) or '-')
        print('No individual matches inferred. Unplaced bytes and unresolved bindings are unverified.')


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('--segment', required=True)
    parser.add_argument('--profile', help='default inferred from definitions in the requested segment')
    parser.add_argument('--extra', action='append', choices=['/Ob1', '/Ob2', '/Oz', '/GA'])
    parser.add_argument('--out', type=Path, help='keep object and report in a fresh subdirectory')
    parser.add_argument('--real', action='store_true', help='also require identical output from DOSBox')
    args = parser.parse_args(argv)
    source = args.source.read_bytes()
    symbols = mapsym.parse(fixture('SIMANTW.SYM'))
    profile, flags = options(source, args.segment, args.profile, args.extra, symbols)
    compiler.verify_lock(read_json(ROOT / 'layout/toolchain.json'))
    logs = {}
    obj = emulate(source, flags, logs)
    out = None
    if args.out:
        args.out.mkdir(parents=True, exist_ok=True)
        out = Path(tempfile.mkdtemp(prefix='unit-', dir=args.out.resolve()))
        print('Output', out)
    if args.real:
        real = authentic(source, flags, out, logs)
        if obj != real:
            raise FormatError(f'objects differ: emulated {sha256(obj)}, DOSBox {sha256(real)}')
    module = omf.parse(obj)
    if ('/Zi' in flags) != ('codeview' in module):
        raise FormatError('CodeView stream does not match the requested profile')
    result = report(module, symbols, args.segment)
    if 'codeview' in module:
        result['codeview'] = module['codeview']
    result.update(profile=profile, flags=flags, real=args.real, object_sha256=sha256(obj),
                  source_sha256=sha256(source), logs=logs)
    if out:
        (out / 'OUTPUT.OBJ').write_bytes(obj)
        write_json(out / 'results.json', result)
    display(result)
    if result['comparison']['result'] == 'COMPARISON_ERROR':
        return 2
    return 0 if result['comparison']['result'] in profiles.GOOD else 1


if __name__ == '__main__':
    try:
        sys.exit(main())
    except (OSError, ValueError, RuntimeError) as exc:
        print('ERROR:', exc, file=sys.stderr)
        sys.exit(2)
