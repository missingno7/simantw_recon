"""Run a reviewed queue from the repository root.

    python tools/integrate_queue.py QUEUE --publish --after python hook.py "{name}" "{subject}"

The hook is an argv vector, never a shell expression. A failing hook leaves
the just-published unit in the checkout. Finish that hook before resuming
with --start NEXT. The final live validation runs before the last hook. A blocked entry is a stop, never an implicit skip.
"""
import argparse
import json
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]


def run(rows, after, start=None):
    if os.environ.get('SIMANTW_WORKER') != 'supervisor' or not after:
        raise ValueError('requires SIMANTW_WORKER=supervisor and a nonempty --after command')
    if not isinstance(rows, list) or not rows:
        raise ValueError('expected a nonempty queue')
    names = [row['name'] for row in rows]
    if len(set(names)) != len(names):
        raise ValueError('duplicate queue name')
    remaining = rows[names.index(start) if start else 0:]
    for i, row in enumerate(remaining):
        name, args = row['name'], row['args']
        if row['dry_run'] != 'passed' or row['blocker']:
            raise ValueError(f"{name} blocked: {row['blocker']}")
        if (not isinstance(args, list) or not args or '--publish' in args
                or not all(isinstance(s, str) and s.strip() for s in [name, row['subject'], *args])):
            raise ValueError(f'invalid entry {name}')
        hook = [s.replace('{name}', name).replace('{subject}', row['subject']) for s in after]
        print('Integrating', name, flush=True)
        subprocess.run([sys.executable, '-B', 'tools/integrate.py', *args, '--publish'],
                       cwd=ROOT, stdin=subprocess.DEVNULL, check=True)
        if i + 1 == len(remaining) or remaining[i+1]['dry_run'] != 'passed' or remaining[i+1]['blocker']:
            print('Validating live checkout before the last hook', flush=True)
            subprocess.run([sys.executable, '-B', 'tools/validate.py'], cwd=ROOT,
                           stdin=subprocess.DEVNULL, check=True)
        print('Published', name, 'running hook', flush=True)
        subprocess.run(hook, cwd=ROOT, stdin=subprocess.DEVNULL, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__, allow_abbrev=False)
    parser.add_argument('queue', type=Path)
    parser.add_argument('--start')
    parser.add_argument('--publish', action='store_true', required=True)
    parser.add_argument('--after', nargs=argparse.REMAINDER, required=True)
    args = parser.parse_args()
    run(json.loads(args.queue.read_text(encoding='utf-8')), args.after, args.start)


if __name__ == '__main__':
    try:
        main()
    except (OSError, KeyError, TypeError, ValueError, subprocess.CalledProcessError) as exc:
        sys.exit('Queue stopped: ' + str(exc))
