"""Preserve compact evidence while keeping grinder transcripts disposable."""
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import codegen_grinder
import tu_assembly
import unit_composer
from common import FormatError, ROOT


class UnitDiagnostics(unittest.TestCase):
    def test_grinder_refuses_tracked_output_before_creation(self):
        for path in ('evidence/recovery/units/example/test',
                     ROOT / 'build' / '..' / 'evidence' / 'experiments' / 'sample'):
            with self.assertRaisesRegex(FormatError, 'verbose grinder output'):
                codegen_grinder.run({}, path)

    def test_test_unit_keeps_summary_and_relocates_details(self):
        spec = dict(status='COMPOSED', source='example.c', source_identity={},
                    flags=[], members=['_example'])
        contribution = dict(segment='_DATA', original_offset=513, length=4, divergences=[], fixups=[])
        result = dict(result='CONFIRMED_MEMBER', contributions=[contribution])
        with patch.object(tu_assembly, 'read_json', return_value=spec), \
                patch.object(tu_assembly, 'identity', return_value={}), \
                patch.object(tu_assembly, 'write_json') as save, \
                patch.object(codegen_grinder, 'run', return_value=dict(results=[dict(comparison=result)])) as run:
            summary = tu_assembly.test_unit('example')
        self.assertEqual(run.call_args.args[1], 'build/unit-diagnostics/example/test')
        self.assertEqual(summary['report'], 'build/unit-diagnostics/example/test/results.json')
        save.assert_called_once_with(tu_assembly.UNITS / 'example/unit.json', spec)
        self.assertEqual(spec['last_test']['result'], 'CONFIRMED_MEMBER')
        with patch.object(unit_composer, 'read_json', side_effect=AssertionError('transcript read')):
            self.assertEqual(unit_composer._target_private_start(spec), ('_DATA', 513))
