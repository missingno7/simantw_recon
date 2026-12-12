"""A response slot is not authority to substitute a diagnostic OBJ."""
import copy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from common import FormatError, fixture, read_json
import whole_link as whole


class WholeLink(unittest.TestCase):
    def test_exact_response_order(self):
        spec = read_json(whole.SPEC)
        text = (whole.SOURCE/'GAME.RSP').read_text(encoding='ascii')
        slots = whole.order(spec,text)
        self.assertIn('Mfp8.OBJ', slots)
        with self.assertRaises(FormatError):
            whole.order(spec,text.replace('CRT.LIB+FP.LIB', 'FP.LIB+CRT.LIB'))
        bad = copy.deepcopy(spec)
        bad['slots']['../BAD.OBJ'] = None
        with self.assertRaises(FormatError):
            whole.order(bad,text)

    def test_partial_or_duplicate_bindings(self):
        game = [dict(symbol=x, identity=dict(sha256='a')) for x in ('f','g')]
        manifest = dict(game_objects=game, runtime_objects=[])
        ledger = dict(targets={'f':{}, 'g':{}}, unit_transfers=[{}])
        spec = dict(slots={'M1.OBJ':dict(public='f',count=2),'M2.OBJ':None})
        objs, issues = whole.resolve(spec, manifest, ledger)
        self.assertEqual(list(objs), ['M1.OBJ'])
        self.assertEqual(issues['partial_ownership'], ['unit_transfers'])
        self.assertEqual(issues['unbound'], ['M2.OBJ'])
        for second in (dict(public='g',count=2),dict(runtime='unknown')):
            spec['slots']['M2.OBJ'] = second
            with self.assertRaises(FormatError):
                whole.resolve(spec,manifest,ledger)
        spec['slots'] = {'M1.OBJ':dict(public='f',count=1)}
        with self.assertRaises(FormatError):
            whole.resolve(spec,manifest,ledger)

    def test_whole_comparison_has_no_masks(self):
        self.assertEqual(whole.compare(b'abc', b'aXcd')['different_bytes'],2)
        self.assertEqual(whole.compare(b'abc', b'ab')['different_bytes'],1)
        with self.assertRaises(FormatError):
            whole.compare(b'abc', b'abc')

    def test_comparator_self_control_is_not_a_construction(self):
        oracle = fixture('SIMANTW.EXE')
        self.assertEqual(whole.compare(oracle,oracle)['different_bytes'],0)
        changed = bytearray(oracle)
        changed[0x490] ^= 1
        self.assertEqual(whole.compare(oracle,changed)['different_bytes'],1)
