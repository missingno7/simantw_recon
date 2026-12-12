"""Short, owned staging paths. Never clean a directory by prefix alone."""
from contextlib import contextmanager
from pathlib import Path
import os
import stat
import re
import shutil
import sys
import tempfile
import time

from common import ROOT, FormatError, identity, read_json
import publication

BUILD = ROOT / 'build'
MARK = '.integrate-stage'
FAILED = '.integrate-failed'


def remove(folder):
    if folder.resolve().parent != BUILD.resolve() or folder.resolve() != folder:
        raise FormatError('unsafe scratch directory ' + str(folder))
    def writable(func, name, error):
        # Windows 3.1 contains read-only files, including WINDPMI.386.
        # Only clear that bit on private, ordinary single-link copies.
        path = Path(name)
        if (func is not os.unlink or not isinstance(error[1], PermissionError)
                or path.resolve() != path or not path.is_relative_to(folder)
                or not path.is_file() or path.stat().st_nlink != 1):
            raise error[1]
        path.chmod(stat.S_IREAD | stat.S_IWRITE)
        func(name)

    for delay in (0, .1, .5, 1):
        try:
            if delay:
                time.sleep(delay)
            # Leave ownership markers until all potentially locked children are gone.
            for child in folder.iterdir():
                if child.name in (MARK, FAILED):
                    continue
                if child.is_dir() and not child.is_symlink():
                    if child.resolve() != child:
                        raise FormatError('unsafe scratch child ' + str(child))
                    shutil.rmtree(child, onerror=writable)
                else:
                    try:
                        child.unlink()
                    except PermissionError:
                        writable(os.unlink, str(child), sys.exc_info())
            (folder / FAILED).unlink(missing_ok=True)
            (folder / MARK).unlink(missing_ok=True)
            folder.rmdir()
            return
        except FileNotFoundError:
            if not folder.exists():
                return
        except OSError:
            if delay == 1:
                raise
    raise FormatError('could not clean ' + str(folder))


def prune(keep, abandoned=False):
    removed = []
    with publication.file_lock(BUILD / 'intake-clean.lock', 30, 'another intake cleanup is active'):
        failures = []
        for folder in BUILD.glob('i-????????'):
            marker = folder / MARK
            if folder.resolve() != folder or not marker.is_file() or marker.resolve() != marker:
                continue
            if (folder / FAILED).is_file():
                failures.append(folder)
            elif abandoned:
                try:
                    with publication.file_lock(marker, 0, 'active stage'):
                        pass
                except FormatError:
                    continue
                failures.append(folder)
        for folder in sorted(failures, key=lambda p: p.stat().st_mtime_ns, reverse=True)[keep:]:
            remove(folder)
            removed.append(folder.name)
    return removed


@contextmanager
def stage_directory():
    BUILD.mkdir(parents=True, exist_ok=True)
    with publication.file_lock(BUILD / 'intake-clean.lock', 30, 'another intake cleanup is active'):
        folder = Path(tempfile.mkdtemp(dir=BUILD, prefix='i-'))
        lock = publication.file_lock(folder / MARK, 0, 'stage already active')
        lock.__enter__()
    try:
        yield str(folder)
    except BaseException:
        with publication.file_lock(BUILD / 'intake-clean.lock', 30, 'another intake cleanup is active'):
            lock.__exit__(None, None, None)
            (folder / FAILED).touch()
        print('Retained failed integration at', folder, file=sys.stderr)
        prune(3)
        raise
    else:
        with publication.file_lock(BUILD / 'intake-clean.lock', 60, 'another intake cleanup is active'):
            lock.__exit__(None, None, None)
            remove(folder)


def orphan(folder, pinned):
    """Old installers copied just OUT.OBJ. Also recognize expired foundation test jobs."""
    if (folder.name.lower() in pinned or not re.fullmatch(r'C[a-z0-9_]{8}', folder.name)
            or not folder.is_dir() or folder.resolve() != folder):
        return False
    files = {f.name for f in folder.iterdir()}
    if files == {'OUT.OBJ'}:
        return (folder / 'OUT.OBJ').is_file()
    if files != {'INPUT.C', 'OUT.OBJ', 'receipt.json', 'stderr.txt', 'stdout.txt'}:
        return False
    # Other tools run concurrently and may still be using recent probes.
    if time.time() - folder.stat().st_mtime < 3600:
        return False
    try:
        r = read_json(folder / 'receipt.json')
        return (r['compiler'] == 'msc600a' and r['exit_code'] == 0
                and r['source'] in ('src/abs.c', 'src/countupd.c', 'src/initapp.c')
                and r['object'] == 'build/' + folder.name + '/OUT.OBJ'
                and identity(folder / 'INPUT.C') == r['source_identity']
                and identity(folder / 'OUT.OBJ') == r['object_identity'])
    except (OSError, KeyError, TypeError, ValueError):
        return False


def clean():
    with publication.publication_lock():
        if publication.JOURNAL.exists() and read_json(publication.JOURNAL)['status'] == 'PREPARED':
            raise FormatError('recover the open publication first')
        manifest = read_json(BUILD / 'recovered/manifest.json')
        paths = [r['object'] for r in manifest['game_objects'] + manifest['runtime_objects']]
        for row in manifest['game_objects']:
            receipt = row['receipt']
            paths.extend(receipt[k] for k in ('object', 'source', 'source_snapshot', 'configuration') if k in receipt)
        pinned = {Path(p).parts[1].lower() for p in paths if len(Path(p).parts) > 1}
        removed = prune(0, abandoned=True)
        for folder in BUILD.glob('C????????'):
            if orphan(folder, pinned):
                remove(folder)
                removed.append(folder.name)
        return dict(removed=removed, protected_receipt_directories=sorted(p for p in pinned if re.fullmatch('c[a-z0-9_]{8}', p)))
