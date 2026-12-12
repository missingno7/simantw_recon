"""Audit boundaries without executing a publication or modifying any receipt."""
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from common import FormatError
import ownership_transfer as transfer
import private_far
import unit_transaction as tx


class ScopeTests(unittest.TestCase):
    def test_explicit_names(self):
        self.assertEqual(tx.requested(None), set())
        self.assertEqual(tx.requested('one,two'), {'one', 'two'})
        for value in ('one,one', 'one,', '', ' one'):
            with self.assertRaises(FormatError):
                tx.requested(value)

    def test_group_disjoint_even_when_equal(self):
        positions = {(10, 4): (0, False)}
        tx.merge(positions, {(10, 5): (0, False)})
        with self.assertRaises(FormatError):
            tx.merge(positions, {(10, 5): (0, False)})

    def test_projection_replaces_both_and_preserves_others(self):
        ledger = dict(targets={'a': {}, 'b': {}, 'keep': {'size': 1}})
        manifest = dict(game_objects=[dict(symbol=s, object='old') for s in ledger['targets']])
        fresh = []
        for s in ('a', 'b'):
            proof = dict(receipt=dict(source=s, flags=[], compiler='msc700'),
                         targets={s: dict(size=1)}, unit=s)
            fresh.append((proof, [dict(symbol=s, object=s)]))
        changed, built = tx.projected(ledger, manifest, fresh)
        self.assertEqual([r['object'] for r in built['game_objects']], ['a', 'b', 'old'])
        self.assertEqual(changed['targets']['a']['unit'], 'a')
        self.assertEqual(ledger['targets']['a'], {})
        fresh[0][1].clear()
        with self.assertRaises(FormatError):
            tx.projected(ledger, manifest, fresh)

    def test_retiring_invalid_implicit_claim_needs_initialized_owner(self):
        mod = dict(segments=[{'class': 'FAR_DATA', 'name': 'PACK', 'length': 2, 'initialized_ranges': []}])
        cmp = dict(contributions=[dict(segment_index=1, original_segment=1, original_offset=0, length=2)])
        exe = dict(segments=[dict(kind='DATA', logical_size=2, file_offset=0)])
        def check(values):
            return tx.rejected_reservation(mod, cmp, exe, b'\xff\xff', values)
        ok = {(1, 0): (255, False), (1, 1): (255, False)}
        self.assertEqual(check(ok)['values'], 'ffff')
        for bad in [{}, {(1, 0): (255, False)}, {**ok, (1, 1): (0, False)}, {**ok, (1, 1): (255, True)}]:
            with self.assertRaises(FormatError):
                check(bad)

    def test_unreviewed_scaffold_cannot_opt_out(self):
        with self.assertRaisesRegex(FormatError, 'unreviewed scaffold'):
            transfer.scaffold_correction({}, {'source': 'other.c'}, {}, {}, {}, {})


class OwnershipTests(unittest.TestCase):
    def setUp(self):
        self.left = {(8, 1): (0, False), (8, 2): (17, False), (8, 3): (0, True), (8, 4): (9, False)}
        self.right = {(8, 2): (17, False), (8, 3): (0, True)}
        self.prefix = {(8, 1)}

    def make(self):
        return transfer.transfer('old', 'a', 'b', self.left, self.right, self.prefix)

    def test_half_open_ranges_keep_prefix_and_suffix(self):
        r = self.make()
        self.assertEqual(r['initialized'], [[8, 2, 4]])
        self.assertEqual(r['retained_prefix'], [[8, 1, 2]])
        self.assertEqual(transfer.ranges([(8, 1), (8, 3), (9, 0)]), [[8, 1, 2], [8, 3, 4], [9, 0, 1]])

    def test_mismatch_and_changed_chain_role(self):
        for k, v in [((8, 2), (99, False)), ((8, 3), (0, False)), ((8, 1), (1, False))]:
            with self.subTest(key=k), patch.dict(self.left, {k: v}), self.assertRaises(FormatError):
                self.make()
        self.right.clear()
        with self.assertRaises(FormatError):
            self.make()

    def test_private_overlap_requires_the_recorded_pair_and_every_position(self):
        members = [(2, [dict(segment=8, base=1, length=3)], []),
                   (1, [], [dict(original_segment=8, original_offset=1, initialized_ranges=[[0, 4]])])]
        keys = self.prefix | self.right.keys()
        private_far.check_owners(members, {}, {(2, 1): keys})
        for wrong in [{}, {(1, 2): keys}, {(2, 1): self.right.keys()}]:
            with self.assertRaises(FormatError):
                private_far.check_owners(members, {}, wrong)

    def test_replay_recomputes_full_proof_intersection(self):
        manifest = dict(game_objects=[dict(symbol=k, identity=dict(sha256=k), object=k,
                                           receipt=dict(source='old.c')) for k in ('a', 'b')])
        recovery = dict(targets={'a': dict(source='old.c', comparison='data_member')})
        measured = {
            'a': (dict(segments=[]), {}, self.left),
            'b': (dict(segments=[dict(length=1, **{'class': 'CODE'})]),
                  dict(private_far_evidence=[dict(segment=8, base=1, zero_prefix=1)]), self.right),
        }
        def replay(records):
            with patch.object(transfer, 'identity', side_effect=lambda path: dict(sha256=path.name)):
                return transfer.checked_transfers(records, manifest, recovery, measured)
        with patch.dict(measured, {}, clear=True), self.assertRaisesRegex(FormatError, 'incomplete member'):
            replay([self.make()])
        cuts, allowed = replay([self.make()])
        self.assertEqual(cuts['a'], self.right.keys())
        self.assertEqual(allowed['b', 'a'], self.prefix | self.right.keys())
        for wrong in [[self.make(), self.make()], [dict(self.make(), initialized=[[8, 1, 5]])],
                      [dict(self.make(), receiver='gone')], [dict(self.make(), source='foreign')]]:
            with self.assertRaises(FormatError):
                replay(wrong)


class GroupFinishTests(unittest.TestCase):
    def exercise(self, drift=False, companion=False):
        from types import SimpleNamespace
        from contextlib import nullcontext
        import os
        import promote
        requests, prepared = [], []
        for name in ('one', 'two'):
            requests.append(SimpleNamespace(reason='whole units', steered=None))
            proof = dict(id=name, publics=[name], unit=name, source_identity={'sha256': name},
                         superseded_recipes={}, comparison={'anchors': {'1': [[1, 0]]}},
                         receipt=dict(object_identity=name))
            prepared.append((dict(unit=name), proof, None, None, {}))

        def fake(name, reason, steered, collect):
            expected = prepared[len(collect)][1]
            receipt = dict(object=name+'.obj', object_identity='changed' if drift and name == 'two' else name,
                           compiler='msc700', source=name+'.c', flags=[])
            proof = dict(expected, receipt=receipt, proof_tools={}, targets={name: dict(size=1)},
                         comparison={'anchors': {1: [(1, 0)]}})
            collect.append((proof, [dict(symbol=name)]))

        result = dict(after={'functions': 2}, audit=dict(members=['one', 'two']))
        if companion:
            result['companion'] = {}
            prepared[1][1]['unit'] = None

        def fake_data(path, reason, collect):
            fake('two', reason, None, collect)
            collect[-1][0]['compiler_profile'] = dict(name='baseline')

        final = dict(status='HYBRID_EXACT', owned={}, debt_total=1, claim_conflicts=dict(bytes=0))
        with patch.dict(os.environ, SIMANTW_WORKER='supervisor'), \
             patch.object(promote, 'promote_data', side_effect=fake_data), \
             patch.object(promote, 'promote_unit', side_effect=fake), \
             patch.object(promote, 'record_provenance'), patch.object(tx, 'write_json') as write, \
             patch.object(tx, 'verify', return_value={}), patch.object(tx.image, 'build', return_value=final), \
             patch.object(tx.intake, 'totals', return_value=result['after']), \
             patch.object(tx.intake, 'validate_stage') as validate, \
             patch.object(tx.publication, 'publication_lock', return_value=nullcontext()), \
             patch.object(tx.publication, 'commit') as commit:
            def call():
                if companion:
                    tx.finish(requests[:1], prepared[:1], dict(targets={}), dict(game_objects=[]),
                              result, prepared[1][1])
                else:
                    tx.finish(requests, prepared, dict(targets={}), dict(game_objects=[]), result)
            if drift:
                with self.assertRaises(FormatError):
                    call()
                commit.assert_not_called()
                write.assert_not_called()
                return
            call()
            commit.assert_called_once()
            validate.assert_called_once()
            self.assertEqual(len(commit.call_args.args[0]['src/recovery.json']['targets']), 2)
            if companion:
                self.assertEqual(result['companion']['receipt_object'], 'two.obj')
                self.assertEqual(commit.call_args.args[0]['src/recovery.json']['targets']['two']['profile'], 'baseline')
            self.assertEqual(write.call_count, 2)
            for item in write.call_args_list:
                self.assertEqual(item.args[1]['ownership_audit'], result['audit'])

    def test_group_one_commit(self):
        self.exercise()

    def test_group_second_drift(self):
        self.exercise(True)


    def test_companion_joins_one_commit_and_cannot_drift(self):
        self.exercise(companion=True)
        self.exercise(drift=True, companion=True)
