"""Bounded scratch, verified comparison sharing and companion data."""
from pathlib import Path
import json
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from common import FormatError, identity, read_json, write_json
import intake_scratch as scratch
import library_match
import unit_transaction
import verify_recovery as vr


class ScratchTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        target = patch.object(scratch, 'BUILD', self.root)
        target.start()
        self.addCleanup(target.stop)

    def test_keep_only_last_three_and_never_delete_live_or_unmarked(self):
        other = self.root / 'i-abcdefgh'
        other.mkdir()
        with scratch.stage_directory() as live:
            self.assertEqual(scratch.prune(0, abandoned=True), [])
            self.assertTrue(Path(live).exists())
        self.assertFalse(Path(live).exists())
        failed = []
        for i in range(5):
            with self.assertRaisesRegex(ValueError, 'failure'), scratch.stage_directory() as path:
                import os
                failed.append(Path(path))
                raise ValueError('failure')
            os.utime(path, (1000+i, 1000+i))
        self.assertEqual([p.exists() for p in failed], [False, False, True, True, True])
        self.assertEqual(len(scratch.prune(0, abandoned=True)), 3)
        self.assertTrue(other.is_dir())

    def test_read_only_toolchain_copy_is_removed(self):
        import stat
        with scratch.stage_directory() as folder:
            copied = Path(folder) / 'SYSTEM/WINDPMI.386'
            copied.parent.mkdir()
            copied.write_bytes(b'copy')
            copied.chmod(stat.S_IREAD)
        self.assertFalse(Path(folder).exists())

    def test_pinned_or_unknown_job_is_protected(self):
        folder = self.root / 'Caaaaaaaa'
        folder.mkdir()
        (folder / 'OUT.OBJ').write_bytes(b'old')
        self.assertTrue(scratch.orphan(folder, set()))
        self.assertFalse(scratch.orphan(folder, {'caaaaaaaa'}))
        (folder / 'notes').touch()
        self.assertFalse(scratch.orphan(folder, set()))

    def test_derived_report_round_trip_and_reference_identity(self):
        from verification_report import pack_report, expand_report
        path = self.root / 'verified-objects.json'
        cmp = dict(result='CONFIRMED_MEMBER', contributions=[1, 2])
        rows = [dict(symbol=x, receipt=dict(object_identity='same'), comparison=cmp) for x in 'ab']
        write_json(path, pack_report(dict(game=rows)))
        self.assertEqual(expand_report(read_json(path)), dict(game=rows))
        stored = json.loads(path.read_text())
        self.assertEqual(stored['game'][1]['comparison'], dict(same_as_game_row=0))
        stored['game'][1]['receipt']['object_identity'] = 'other'
        path.write_text(json.dumps(stored))
        with self.assertRaises(FormatError):
            expand_report(read_json(path))


class Gates(unittest.TestCase):
    def test_alias_is_exact(self):
        target = dict(kind='import', module='KEYBOARD', ordinal=131)
        self.assertEqual(library_match.keyboard_alias({'MapVirtualKey': target})['MAPVIRTUALKEY'], target)
        for t in (dict(target, ordinal=130), dict(target, module='USER')):
            self.assertNotIn('MAPVIRTUALKEY', library_match.keyboard_alias({'MapVirtualKey': t}))
            table = dict(MapVirtualKey=target, MAPVIRTUALKEY=t)
            self.assertEqual(library_match.keyboard_alias(table)['MAPVIRTUALKEY'], t)

    def test_companion_cannot_replace_existing_data(self):
        import promote
        proof = dict(verify_only=True, source_identity=identity(Path(__file__)), superseded_recipes={},
                     targets={'_x': dict(comparison='data_member')})
        with patch.object(promote, 'promote_data', return_value=dict(admission='PASSED', evidence='trial')) as check, \
             patch.object(unit_transaction, 'read_json', return_value=proof):
            self.assertEqual(unit_transaction.companion(Path(__file__), 'reason', {}), proof)
            check.assert_called_once_with(Path(__file__), 'reason', verify_only=True)
            with self.assertRaises(FormatError):
                unit_transaction.companion(Path(__file__), 'reason', {'_x': {}})

    def test_cache_scope_and_later_public_coverage(self):
        from contextlib import ExitStack
        target = dict(comparison='member', source='x.c', compiler='msc700', flags=['/AL'], size=1)
        receipt = dict(source='x.c', compiler='msc700', flags=['/AL'], source_identity=dict(sha256='s'),
                       object_identity=dict(sha256='o'))
        manifest = dict(game_objects=[dict(symbol=k, identity=dict(sha256='o'), receipt=receipt, object='a')
                                      for k in 'ab'], runtime_objects=[])
        targets = {k: target for k in 'ab'}
        with ExitStack() as stack:
            def mock(obj, name, value):
                return stack.enter_context(patch.object(obj, name, return_value=value))
            mock(vr, 'identity', dict(sha256='o'))
            mock(vr, 'fixture', b'')
            mock(vr, 'read_json', dict(members=[], unique_code_bytes=0))
            mock(vr, 'import_symbols', {})
            mock(Path, 'read_bytes', b'')
            for mod in (vr.ne, vr.mapsym, vr.omf):
                mock(mod, 'parse', {})
            receipts = mock(vr, 'validate_receipt', None)
            gate = mock(vr, 'check_member', dict(result='CONFIRMED_MEMBER'))
            coverage = mock(vr, 'check_coverage', None)
            vr.verify(manifest, targets, publish=False)
            self.assertEqual(receipts.call_count, 2)
            gate.assert_called_once()
            self.assertEqual(coverage.call_args.args[2], {'b': target})
            coverage.side_effect = FormatError('bad second public')
            with self.assertRaisesRegex(FormatError, 'second public'):
                vr.verify(manifest, targets, publish=False)
            self.assertEqual(gate.call_count, 2)
