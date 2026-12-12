"""Reject unreviewed segment substitutions and edits to in-code tables."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import assembler
from common import FormatError
import recovery_gate as gate


class PackedGraphicsTests(unittest.TestCase):
    def test_exact_input_and_physical_segment(self):
        target = dict(segment=4, code_segment='_TEXT')
        self.assertEqual(len(gate._PACKED_GRAPHICS), 6)
        for digest, name in gate._PACKED_GRAPHICS.items():
            obj = dict(sha256=digest)
            seg = {'name': name, 'class': 'CODE', 'alignment': 2, 'combine': 2}
            self.assertTrue(gate._packed_graphics(obj, seg, target))
            self.assertFalse(gate._packed_graphics({}, seg, target))
            self.assertFalse(gate._packed_graphics(dict(sha256='0'*64), seg, target))
            for change in (dict(segment=2), dict(code_segment='GR_MODULE')):
                self.assertFalse(gate._packed_graphics(obj, seg, dict(target, **change)))
            for change in (dict(name='OTHER'), dict(alignment=1), dict(combine=0), {'class': 'DATA'}):
                self.assertFalse(gate._packed_graphics(obj, dict(seg, **change), target))

    def test_unreviewed_pair_table(self):
        with self.assertRaisesRegex(FormatError, 'byte data'):
            assembler.check_asm_source(
                "SIMTWO_MODULE SEGMENT WORD PUBLIC 'CODE'\nMonoPair LABEL BYTE\n"
                "    DB (15 SHL 4) OR 15\nSIMTWO_MODULE ENDS\nEND\n")
