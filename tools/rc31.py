"""Pinned RC 3.10 recipe and absolute resource comparison. No LINK credit."""
import os
import re
import shutil
import subprocess
from pathlib import Path

from common import ROOT, FormatError, Reader, identity, relative, sha256
import ne

SCRIPT = ROOT / 'src/rc31/SIMANT.RC'
SCOPE = 'RC 3.10 exact resource table and 41 payloads at absolute file offsets'
COMMANDS = ['RC /r SIMANT.RC', 'RC /t /30 SIMANT.RES TEST.EXE']
VERSION = 'sdk310-rc-sdk300-rcpp'
TOOLS = {
    'RC.EXE': ('toolchain/sdk310/RESTOOLS/RC.EXE', 57085,
               'c281b5a526ea1b317a40f36de5f4c1170687d31597e60f49c4d599fd329be22b'),
    'RCPP.EXE': ('toolchain/sdk300/RESTOOLS/RCPP.EXE', 129907,
                 'f7fba2e6f2fa885975b01061403895a262cee1c70b33e4d1af0e1f57281fd4b5'),
    'RCPP.ERR': ('toolchain/sdk300/RESTOOLS/RCPP.ERR', 14393,
                 '53c4d172d684080c45c1b94f5eeaa7c514ce0147aa2fd2d52cadc29a04671217'),
}
RUNNER = 'toolchain/dosbox-x/bin/x64/Release/dosbox-x.exe'


def toolchain():
    import compiler
    from common import read_json
    lock = ROOT / 'layout/toolchain.json'
    pins = read_json(lock)
    compiler.verify_lock(pins)
    files = {}
    for name, (path, size, digest) in TOOLS.items():
        actual = identity(ROOT / path)
        if actual != dict(size=size, sha256=digest):
            raise FormatError('RC 3.10 input changed: ' + path)
        files[name] = dict(path=path, identity=actual)
    runner = identity(ROOT / RUNNER)
    if pins['files'].get(RUNNER) != runner:
        raise FormatError('unlocked RC runner')
    return dict(candidate=VERSION, tools=files, commands=COMMANDS,
                runner=dict(path=RUNNER, identity=runner), toolchain_lock=identity(lock))


def source(script):
    import json
    from resources import source_identity
    tree = source_identity()
    if script.is_symlink() or not script.resolve().is_relative_to(ROOT.resolve()):
        raise FormatError('invalid RC 3.10 source path')
    files = {path: value for path, value in tree['files'].items()
             if path.startswith('src/resources/payloads/')}
    files[relative(script)] = identity(script)
    return dict(root='src', files=files, tree_sha256=sha256(
        json.dumps(files, sort_keys=True, separators=(',', ':')).encode()))


def check_unbound(raw):
    # LINK may omit the zero high word of a trailing far pointer. RC restores
    # it from the allocation size. Only the final NE is a loader image.
    if raw[:2] != b'MZ':
        raise FormatError('missing DOS signature')
    base = Reader(raw, 60).u32()
    h = Reader(raw, base).take(64)
    if base < 64 or h[:2] != b'NE' or h[54] != 2 or Reader(h, 12).u16() & 0x2000:
        raise FormatError('invalid Windows LINK header')
    count = Reader(h, 28).u16()
    segments, resources, residents = Reader(h, 34).unpack('3H')
    if (not count or segments < 64 or segments + count * 8 != resources or
            resources != residents or base + residents >= len(raw)):
        raise FormatError('RC 3.10 needs a resource-free LINK output')


def bind(executable, script, work, inputs, tools):
    """Compile and bind only on fresh copies. Never mount the repository."""
    d = Path(work) / VERSION
    d.mkdir()
    raw = executable.read_bytes()
    check_unbound(raw)
    test = d / 'TEST.EXE'
    test.write_bytes(raw)
    for name, entry in tools['tools'].items():
        shutil.copyfile(ROOT / entry['path'], d / name)
        if identity(d / name) != entry['identity']:
            raise FormatError('changed RC tool copy')
    for path, pin in inputs['files'].items():
        dest = d / ('SIMANT.RC' if path == relative(script) else Path(path).relative_to('src/resources'))
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / path, dest)
        if identity(dest) != pin:
            raise FormatError('changed RC input copy')
    (d / 'GO.BAT').write_text(
        '@echo off\nset PATH=W:\\\n' + COMMANDS[0] + ' > C.LOG\nif errorlevel 1 goto failed\n' +
        COMMANDS[1] + ' > B.LOG\nif errorlevel 1 goto failed\necho ok > DONE.TXT\n:failed\nexit\n',
        encoding='ascii', newline='\r\n')
    conf = d / 'RUN.CONF'
    conf.write_text('[sdl]\noutput=surface\nshowmenu=false\n[mixer]\nnosound=true\n'
                    '[dosbox]\nmemsize=32\n[cpu]\ncycles=max\n[autoexec]\nmount w "' +
                    str(d) + '"\nw:\nGO.BAT\nexit\n', encoding='ascii', newline='\r\n')
    env = {k: v for k, v in os.environ.items() if k.upper() in ('SYSTEMROOT', 'WINDIR', 'COMSPEC')}
    env.update(SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy',
               **{k: str(d) for k in ('TMP', 'TEMP', 'APPDATA', 'LOCALAPPDATA', 'USERPROFILE', 'HOME')})
    result = subprocess.run([ROOT / RUNNER, '-conf', conf, '-fastlaunch', '-nogui', '-nomenu',
                             '-noconsole'], cwd=d, capture_output=True, env=env, timeout=60)
    if result.returncode or not (d / 'DONE.TXT').is_file() or not (d / 'SIMANT.RES').is_file():
        logs = ''.join(p.read_text(encoding='latin1') for p in d.glob('*.LOG'))
        raise FormatError('RC 3.10 failed: ' + logs[-1000:])
    if raw != executable.read_bytes() or inputs != source(script):
        raise FormatError('RC input changed during build')
    return dict(version=VERSION, tools=tools['tools'], test_input=identity(executable),
                rc_output=identity(d / 'SIMANT.RES'), output=identity(test)), test


def table(image):
    rows = [r for r in image['file_regions'] if r['kind'] == 'RESOURCE_TABLE']
    if len(rows) != 1 or rows[0]['start'] >= rows[0]['end']:
        raise FormatError('missing or ambiguous resource table')
    return rows[0]['start'], rows[0]['end']


def prove(original, candidate, script):
    """All ranges come from two independent parses. No sector normalization."""
    oracle, built = ne.parse(original), ne.parse(candidate)
    start, end = table(oracle)
    if table(built) != (start, end):
        raise FormatError('resource table location or extent differs')
    if len(oracle['resources']) != 41 or len(built['resources']) != 41:
        raise FormatError('expected exactly 41 resources')
    if oracle['resource_alignment_shift'] != built['resource_alignment_shift']:
        raise FormatError('resource shift differs')
    if original[start:end] != candidate[start:end]:
        first = next(i for i in range(start, end) if original[i] != candidate[i])
        raise FormatError('raw resource table differs at %#x' % first)
    names = re.findall(rb'^([A-Z][A-Z0-9_]*)\s+(CURSOR|ICON|DIALOG|ACCELERATORS)\b', script, re.M)
    kinds = {b'CURSOR': 12, b'ICON': 14, b'DIALOG': 5, b'ACCELERATORS': 9}
    if [(kinds[t], name.decode('ascii')) for name, t in names] != [
            (r['type']['id'], r['identity']['name']) for r in oracle['resources'] if 'name' in r['identity']]:
        raise FormatError('RC 3.10 source name/type order differs')
    mappings = []
    for i, (left, right) in enumerate(zip(oracle['resources'], built['resources'])):
        a, b = left['offset'], left['offset'] + left['size']
        if (right['offset'], right['size']) != (a, b - a) or original[a:b] != candidate[a:b]:
            raise FormatError('absolute payload differs for resource %d' % i)
        if left != right or left['type'].get('id') == 15:
            raise FormatError('parsed resource row differs or includes RT_NAMETABLE')
        span = dict(start=a, end=b, size=b - a)
        mappings.append(dict(oracle_index=i, compiled_index=i, type=['id', left['type']['id']],
                             oracle_identity=left['identity'], compiled_identity=right['identity'],
                             oracle_range=span, compiled_range=span, sha256=sha256(candidate[a:b])))
    return dict(resource_count=41, compiled_resource_count=41,
                resource_alignment_shift=built['resource_alignment_shift'],
                relative_data_layout_exact=True, table_credit=True, uncredited=[], resources=mappings,
                table=dict(start=start, end=end, size=end-start, sha256=sha256(candidate[start:end])))
