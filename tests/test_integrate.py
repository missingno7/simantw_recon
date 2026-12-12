"""Supervisor intake boundaries. No live compilation or publication."""
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from common import FormatError, sha256, write_json
import integrate as intake
import publication


class ProjectionTests(unittest.TestCase):
    def test_validate_replacement_and_propagate_failure(self):
        import os
        from common import read_json
        with tempfile.TemporaryDirectory() as tmp, patch.object(intake, 'ROOT', Path(tmp)), \
             patch.dict(os.environ, TMP=tmp), patch.object(intake, 'validate_stage') as gate:
            root = Path(tmp)
            with self.assertRaisesRegex(FormatError, 'isolated'):
                intake.validate_projection({}, {}, {}, {})
            gate.assert_not_called()
            write_json(root / 'build/request.json', [{}])
            result, ledger, manifest = dict(after={}), dict(unit_transfers=[{}]), dict(game_objects=[])
            verified = dict(game=[], runtime=[], game_functions=1)
            gate.side_effect = FormatError('validation failed')
            with self.assertRaisesRegex(FormatError, 'validation failed'):
                intake.validate_projection(result, ledger, manifest, verified)
            gate.assert_called_once_with(result)
            self.assertEqual([read_json(root / name) for name in publication.CORE],
                             [ledger, manifest, verified, dict(game_functions=1)])


class AssignmentTests(unittest.TestCase):
    def setUp(self):
        self.comp = dict(id='test:CAFE', segment='TEST_MODULE', publics=['_first', '_last'])
        self.old = dict(context='test:CAFE', symbols=[], id='old', profile='ogi')
        self.cat = dict(profiles={'ogi': dict(flags=['/Oegilw'])}, contexts={}, common_flags=['/AL'],
                        segment_flag='/NT', assignments=[self.old, dict(id='other', context='test:FACE')])

    def assign(self):
        return intake.assign(self.cat, self.comp, 'ogi', '/Ob2', ['RESULTS.json'], 'strict controls')

    def test_derives_from_component_and_preserves_neighbour(self):
        self.assertEqual(self.assign(), 'ogi-ob2')
        self.assertEqual(intake.profiles.profile_flags('ogi-ob2', 'TEST_MODULE', self.cat),
                         ['/AL', '/Oegilw', '/NTTEST_MODULE', '/Ob2'])
        winner, other = self.cat['assignments']
        self.assertEqual(other, dict(id='other', context='test:FACE'))
        self.assertEqual(winner['supersedes'], 'old')
        self.assertEqual(winner['strength'], 'STRICT')
        self.assertEqual(winner['symbols'], [])

    def test_context_order_is_significant(self):
        self.cat['contexts']['test:CAFE'] = dict(self.comp, publics=['_last', '_first'])
        with self.assertRaisesRegex(FormatError, 'topology'):
            self.assign()

    def test_refuse_broader_scope_and_incompatible_profile(self):
        self.old['symbols'] = ['_other']
        with self.assertRaisesRegex(FormatError, 'broader'):
            self.assign()
        self.cat['profiles']['ogi-ob2']['parents'] = ['og']
        with self.assertRaisesRegex(FormatError, 'incompatible'):
            self.assign()

    def test_multiple_old_sources_must_all_be_complete(self):
        current = {'a': dict(source='x'), 'b': dict(source='y'), 'c': dict(source='x')}
        with self.assertRaisesRegex(FormatError, 'also owned by old sources: c'):
            intake.prior_recipes(current, ['a', 'b'])
        self.assertEqual(intake.prior_recipes(current, ['a', 'b', 'c', 'd']), current)


class ControlTests(unittest.TestCase):
    def test_measured_neutral_is_distinct_from_a_negative(self):
        cp = intake.profiles
        comp = cp.unit_context('simant1:75F4')
        previous = {comp['id']: 'baseline'}
        assignment = dict(context=comp['id'], previous_profiles=previous)
        trial = dict(component=comp['id'], previous_profiles=previous, settings={},
                     functions=[dict(symbol=n, settings={}) for n in comp['publics']])
        for name, outcome in [('baseline', 'neutral'), ('unit', 'winner')]:
            trial['settings'][name] = dict(flags=cp.profile_flags(name, comp['segment']),
                result='STRONGLY_SUPPORTED_MEMBER', issues=[], outcome=outcome,
                dosbox_sha256='1' * 64, c2_emu_sha256='1' * 64)
            for f in trial['functions']:
                f['settings'][name] = dict(exact=True)
        cat = cp.catalog()
        cp._check_unit_trial(cat, assignment, comp, trial)
        for change in (dict(outcome='rejected'), dict(result='COMPARISON_ERROR'),
                       dict(dosbox_sha256='2' * 64), dict(flags=[])):
            with patch.dict(trial['settings']['baseline'], change), self.assertRaises(FormatError):
                cp._check_unit_trial(cat, assignment, comp, trial)
        trial['functions'][0]['settings']['unit']['exact'] = False
        with self.assertRaises(FormatError):
            cp._check_unit_trial(cat, assignment, comp, trial)

    def test_whole_component_union_must_be_contiguous_and_complete(self):
        cp = intake.profiles
        comp = cp.unit_context('simtwo:1378', 'simtwo:3E6C')
        self.assertEqual(len(comp['publics']), 24)
        self.assertEqual(comp['publics'][-3:], ['_Reproduce', '_StartMigrate', '_EndMigrate'])
        with self.assertRaises(FormatError):
            cp.unit_context('simtwo:3E6C', 'simtwo:1378')
        with self.assertRaises(FormatError):
            cp.unit_context('simone:56DA', 'simtwo:1378')
        cat = dict(contexts={'wide': dict(publics=comp['publics'] + ['_InitSow'])},
                   assignments=[dict(id='other', context='wide')])
        with self.assertRaisesRegex(FormatError, 'partially'):
            intake.assign_unit(cat, comp, {}, [], 'test')

    def test_parent_must_be_a_real_refutation(self):
        intake.WORK.mkdir(exist_ok=True, parents=True)
        with tempfile.TemporaryDirectory(dir=intake.WORK) as tmp, patch.object(intake, 'ROOT', Path(tmp)), \
                patch.object(intake.subprocess, 'run') as run:
            root = Path(tmp)
            (root / 'source.c').write_bytes(b'input')
            trial = root / 'build/controls/profile/unit-trial'
            trial.mkdir(parents=True)
            (trial / 'OUTPUT.OBJ').write_bytes(b'output')
            run.return_value.stdout = run.return_value.stderr = ''
            for verdict, code in [('CONFIRMED_MEMBER', 0), ('UNPLACED', 1), ('COMPARISON_ERROR', 2)]:
                run.return_value.returncode = code
                write_json(trial / 'results.json', dict(real=True, comparison=dict(result=verdict),
                           source_sha256=sha256(b'input'), object_sha256=sha256(b'output'), code_bytes=1,
                           flags=intake.profiles.profile_flags('og', 'TEST_MODULE')))
                with self.subTest(verdict=verdict), self.assertRaises(FormatError):
                    intake.control('source.c', 'TEST_MODULE', 'og', None, negative=True)
                self.assertIn('--real', run.call_args.args[0])

    def test_proof_scope_must_cover_the_component(self):
        spec = dict(unit='u', members=['a', 'b'], source_identity='input')
        winner = dict(flags=[], object_sha256='sha')
        proof = dict(publics=['a'], targets={'a': {}}, unit='u', admitted=True, verify_only=True,
                     receipt=dict(object_identity=dict(sha256='sha'), flags=[]), source_identity='input')
        with patch.object(intake, 'recipes', return_value={}), self.assertRaisesRegex(FormatError, 'scope'):
            intake.preflight(spec, proof, winner, {})


class PreservationTests(unittest.TestCase):
    def test_only_identical_retiring_private_zero_fill_can_carry(self):
        fill = {(9, 0x7220): 0, (9, 0x7221): 0}
        old = {'small': fill, 'big': fill}
        neighbor = dict(original_segment=9, original_offset=0x7222, length=2)
        check = intake.carry_zero_fill
        self.assertEqual(check(old, fill, set(), [('next', [neighbor])]), {
            '0009:7220': ['big', 'small'], '0009:7221': ['big', 'small']})
        for prior, new in (({}, fill), (old, {}), (old, {(9, 0x7220): 0}),
                           (old, fill | {(9, 0x7222): 0}),
                           (dict(old, other={(9, 0x7221): 0}), fill),
                           ({'a': {(9, 1): 1}}, {(9, 1): 1})):
            with self.assertRaises(FormatError):
                check(prior, new, set(), [])
        with self.assertRaisesRegex(FormatError, 'initialized'):
            check(old, fill, {(9, 0x7220)}, [])
        with self.assertRaisesRegex(FormatError, 'retained'):
            check(old, fill, set(), [('other', [dict(neighbor, original_offset=0x7221)])])

    def setUp(self):
        self.exe = dict(segments=[dict(file_offset=100)])
        self.before = dict(status='HYBRID_EXACT', problems=[], debt_total=2, claim_conflicts=dict(bytes=0),
                           intervals=dict(DATA=[dict(start=102, end=104)]))
        self.after = dict(self.before, intervals={}, debt_total=0)
        self.prior = {(1, 0): (22, False), (1, 1): (0, True)}
        self.new = {**self.prior, (1, 2): (8, False), (1, 3): (9, False)}

    def check(self):
        intake.check_ranges(self.prior, self.new, self.exe, self.before, self.after)

    def test_accept_new_raw_positions(self):
        self.check()

    def test_preserve_chain_role_and_value(self):
        for value in ((0, False), (1, True), None):
            self.new[1, 1] = value
            with self.assertRaisesRegex(FormatError, '0001:0001'):
                self.check()

    def test_no_netting_overlaps_or_debt(self):
        self.new[1, 4] = (5, False)
        with self.assertRaisesRegex(FormatError, 'new overlap at 0001:0004'):
            self.check()
        self.after['intervals'] = dict(DATA=[dict(start=104, end=105)])
        with self.assertRaisesRegex(FormatError, 'new raw debt'):
            self.check()

    def test_both_images_must_be_exact(self):
        for report in (self.before, self.after):
            with patch.dict(report, status='NOT_EXACT'), self.assertRaisesRegex(FormatError, 'image failed'):
                self.check()


class TransactionTests(unittest.TestCase):
    def test_failure_after_side_files_restores_checkout(self):
        intake.WORK.mkdir(exist_ok=True, parents=True)
        with tempfile.TemporaryDirectory(dir=intake.WORK) as tmp:
            root = Path(tmp)
            stage = root / 'stage'
            journal = root / 'build/publication.json'
            for name in publication.CORE:
                write_json(stage / name, {'new': True})
            write_json(stage / 'unit/unit.json', {})
            write_json(stage / intake.CATALOG, {'changed': True})
            write_json(root / intake.CATALOG, {'old': True})
            old = (root / intake.CATALOG).read_bytes()

            def fail(values, label):
                write_json(journal, {'status': 'PREPARED'})
                write_json(root / publication.CORE[0], {})
                raise OSError('simulated failure')

            with patch.object(intake, 'ROOT', root), patch.object(publication, 'JOURNAL', journal), \
                    patch.object(publication, 'commit', side_effect=fail), self.assertRaisesRegex(OSError, 'simulated'):
                intake.install(stage, ['unit/unit.json', intake.CATALOG], 'test')
            self.assertFalse((root / 'unit').exists())
            self.assertFalse(journal.exists())
            self.assertFalse((root / publication.CORE[0]).exists())
            self.assertEqual((root / intake.CATALOG).read_bytes(), old)


if __name__ == '__main__':
    unittest.main()
