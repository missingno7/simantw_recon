from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from common import FormatError, ROOT, recipes, sha256
import assembler


class ReviewedTables(unittest.TestCase):
    def test_no_generic_table_exception(self):
        for body in ['DB 0', 'x DB 0FFh', 'DB (0FFh SHL (8 - 1)) AND 0FFh',
                     "DB 'C' XOR NoticeKey", 'x BYTE 0', 'DB (WhitePixel SHL 4) OR BlackPixel']:
            with self.assertRaises(FormatError):
                assembler.check_asm_source("SIMTWO_MODULE SEGMENT BYTE PUBLIC 'CODE'\n" +
                    'MonoPair LABEL BYTE\n' + body + '\nSIMTWO_MODULE ENDS\nEND\n')

    def test_only_exact_reviewed_inputs(self):
        for symbol, stem, label in [('_DrawChar', 'DrawCharMask', 'LeftMask'),
                                    ('_ConvertMonoToTandy', 'MonoPairs', 'MonoPair')]:
            source = ROOT / recipes()[symbol]['source']
            if label not in source.read_text(encoding='latin1'):
                # Before admission CI may not have the worker drafts.
                source = ROOT / 'build/workers/s-small' / (stem + '.asm')
                if not source.exists():
                    continue
            data = source.read_bytes().replace(b'\r\n', b'\n')
            self.assertIn(sha256(data), assembler._REVIEWED_CS_DATA)
            self.assertTrue(assembler.check_asm_source(data.replace(b'\n', b'\r\n')))
            for changed in (data.replace(b'    DB ', b'    DB 0\n    DB ', 1),
                            data.replace(b' PROC FAR', b' PROC NEAR'),
                            data.replace(label.encode(), b'OtherTable'),
                            data.replace(b'    DB ', b'    BYTE ', 1)):
                with self.assertRaises(FormatError):
                    assembler.check_asm_source(changed)
