"""Queue boundary tests. No compiler, publication or hook is started."""
from pathlib import Path
import os
import subprocess
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import compiler_profiles
import integrate_queue as queue
from common import sha256


@patch.dict(os.environ, SIMANTW_WORKER='supervisor')
@patch.object(queue.subprocess, 'run')
class Queue(unittest.TestCase):
    def setUp(self):
        self.rows = [dict(name=x, args=[x+'.c', '--reason', 'two words'], subject='Admit '+x,
                          dry_run='passed', blocker=None) for x in ('a', 'b')]
        self.after = ['hook', '{name}', '{subject}']

    def test_exact_arguments_and_order(self, run):
        queue.run(self.rows, self.after)
        calls = [c.args[0] for c in run.call_args_list]
        self.assertEqual(len(calls), 5)
        self.assertEqual(calls[0][-4:], ['a.c', '--reason', 'two words', '--publish'])
        self.assertEqual(calls[1], ['hook', 'a', 'Admit a'])
        self.assertEqual(calls[2][-4:], ['b.c', '--reason', 'two words', '--publish'])
        self.assertEqual(calls[3][-1], 'tools/validate.py')
        self.assertEqual(calls[4], ['hook', 'b', 'Admit b'])
        self.assertTrue(all(c.kwargs['check'] and not c.kwargs.get('shell') for c in run.call_args_list))

    def test_stops_on_either_failure(self, run):
        for i in range(5):
            run.reset_mock()
            run.side_effect = [None] * i + [subprocess.CalledProcessError(1, 'test')]
            with self.assertRaises(subprocess.CalledProcessError):
                queue.run(self.rows, self.after)
            self.assertEqual(run.call_count, i + 1)

    def test_blocker_and_resume(self, run):
        self.rows[0].update(dry_run='blocked', blocker='overlap')
        with self.assertRaisesRegex(ValueError, 'overlap'):
            queue.run(self.rows, self.after)
        run.assert_not_called()
        queue.run(self.rows, self.after, start='b')
        self.assertEqual(run.call_count, 3)

    def test_refuse_unsafe_inputs(self, run):
        for rows, hook in [(self.rows, []), (self.rows * 2, self.after),
                           ([dict(self.rows[0], args=['--publish'])], self.after)]:
            with self.assertRaises(ValueError):
                queue.run(rows, hook)
        with patch.dict(os.environ, SIMANTW_WORKER='worker'), self.assertRaises(ValueError):
            queue.run(self.rows, self.after)
        run.assert_not_called()


class NegativeControl(unittest.TestCase):
    def test_requires_authenticated_nonrelocatable_entry_difference(self):
        obj = b'mock'
        result = dict(result='NO_COMPLETE_MATCH', control_object_hex=obj.hex(),
                      dosbox_sha256=sha256(obj), c2_emu_sha256=sha256(obj))
        code = dict(index=1, name='CODE', length=6, data_hex='c80200000000',
                    initialized_ranges=[[0, 6]], **{'class': 'CODE'})
        module = dict(segments=[code], publics=[dict(name='_f', segment=1, offset=0)], fixups=[])
        sym = dict(segments=[dict(name='CODE', number=1, symbols=[dict(name='_f', offset=0)])])
        image = dict(segments=[dict(kind='CODE', logical_size=6, file_offset=0, relocations=[])])
        def rejected(**changes):
            return compiler_profiles.refuted_unit_control(dict(result, **changes), 'CODE', ['_f'])
        with patch('compiler_profiles.fixture', return_value=bytes.fromhex('c80600000000')), \
             patch('mapsym.parse', return_value=sym), patch('omf.parse', return_value=module), \
             patch('ne.parse', return_value=image):
            self.assertTrue(rejected())
            with patch.dict(module, publics=[dict(name='_g', segment=1, offset=4), *module['publics']]):
                second = dict(name='_g', offset=4)
                sym['segments'][0]['symbols'].append(second)
                self.assertFalse(rejected())
                self.assertTrue(compiler_profiles.refuted_unit_control(result, 'CODE', ['_f', '_g']))
                second['offset'] += 1
                self.assertFalse(compiler_profiles.refuted_unit_control(result, 'CODE', ['_f', '_g']))
            self.assertFalse(rejected(control_object_hex=''))
            self.assertFalse(rejected(dosbox_sha256='wrong'))
            self.assertFalse(rejected(result='COMPARISON_ERROR'))
            module['fixups'].append(dict(segment=1, offset=1))
            self.assertFalse(rejected())
            module['fixups'].clear()
            code['data_hex'] = 'c80600000000'
            self.assertFalse(rejected())


class RetainedOwner(unittest.TestCase):
    def test_require_complete_unique_initialized_coverage(self):
        from common import FormatError
        from integrate import retained_zero_owners
        a, b = (9, 0x7876), (9, 0x7877)
        claims = {a: 0, b: 0}
        full = {a: (0, False), b: (0, False)}
        self.assertEqual(retained_zero_owners(claims, [('array', full)]),
                         {'0009:7876': 'array', '0009:7877': 'array'})
        for kept in [[], [('x', {a: (0, False)})], [('x', {a: (1, False), b: (0, False)})],
                     [('x', {a: (0, True), b: (0, False)})], [('x', full), ('y', full)]]:
            with self.assertRaises(FormatError):
                retained_zero_owners(claims, kept)
