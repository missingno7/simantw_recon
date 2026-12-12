"""Controls for whole-object diagnostics, including the two real pilot identities."""
import contextlib
import io
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import unit_check as uc
from common import FormatError, ROOT, read_json, sha256

PILOT = ROOT / 'evidence/experiments/ob2-pilot/simant1'
ARGS = [str(PILOT / 'simant1.c'), '--segment', 'SIMANT1_MODULE']


class UnitCheckTests(unittest.TestCase):
    def test_global_profile_and_separate_diagnostic_switches(self):
        symbols = uc.mapsym.parse(uc.fixture('SIMANTW.SYM'))
        segment = 'SIMTWO_MODULE'
        name, flags = uc.options(b'', segment, 'unit', None, symbols)
        self.assertEqual(flags, ['/AL', '/G2', '/Gs', '/Oegilwz', '/Ob2', '/GA', '/NTSIMTWO_MODULE'])
        self.assertEqual(uc.profiles.identify_profile(flags), (name, segment))
        _, diag = uc.options(b'', segment, 'ogi', ['/Ob2', '/Oz', '/GA'], symbols)
        self.assertEqual(sorted(diag), sorted(flags))
        self.assertEqual(uc.options(b'', segment, name, ['/Oz', '/GA'], symbols)[1], flags)
        with self.assertRaises(FormatError):
            uc.options(b'', segment, name, '/Ob1', symbols)

    def test_bitmap_restarts_are_an_exact_pair_in_both_logs(self):
        def message(name, line):
            return (f"input.c({line}) : warning C4713: {name}: INTERNAL COMPILER ERROR; restarting\n"
                    "\t\t(compiler file '@(#)grammar.c:1.147', line 155)\n"
                    "\t\tContact Microsoft Product Support Services\n")
        a, b = message('CopyBitmap2', 451), message('CopyMonoBitmap', 510)
        pair = a + b
        self.assertEqual(uc.checked_restarts('input.c\n' + pair, pair.replace('\n', '\r\n')), [
            dict(warning='C4713', function='CopyBitmap2', source_line=451),
            dict(warning='C4713', function='CopyMonoBitmap', source_line=510)])
        self.assertEqual(uc.checked_restarts('input.c\n', ''), [])
        for bad in (a, b, b + a, a + pair, pair + b, pair * 2, 'x' + pair,
                    pair + 'error', 'ignoring unknown option\n' + pair, pair + 'warning C4713',
                    *(pair.replace(t, 'other') for t in ('4713', 'CopyBitmap2', 'CopyMonoBitmap',
                                                         '451', '510', 'grammar.c', '1.147', '155'))):
            with self.subTest(bad=bad), self.assertRaises(FormatError):
                uc.checked_restarts(bad, bad)
        for logs in ((pair, ''), ('', pair), (pair, a), (pair, pair + 'error')):
            with self.assertRaises(FormatError):
                uc.checked_restarts(*logs)

    def test_only_the_documented_restart_is_recognized(self):
        warning = ("input.c(629) : warning C4713: GetMyDis: INTERNAL COMPILER ERROR; restarting\r\n"
                   "\t\t(compiler file '@(#)reg86.c:1.26', line 1022)\r\n")
        self.assertEqual(uc.checked_restarts(warning, warning)[0]['function'], 'GetMyDis')
        for bad in (warning + '\n' + warning, warning + '\n' + uc.BITMAP_LOG, warning.replace('629', '628')):
            with self.assertRaises(FormatError):
                uc.checked_restarts(warning, bad)
        self.assertTrue(uc.RESTART.search(warning))
        for token in ('GetMyDis', '1022', 'reg86.c', '4713', 'restarting'):
            self.assertFalse(uc.RESTART.search(warning.replace(token, 'other')))

    def pilot(self, expected_status, *extra):
        # Freeze the earlier admission set so the tests survive publication.
        prior = {r['symbol']: {} for r in read_json(PILOT / 'RESULTS.json')['functions'] if r['admitted']}
        output = io.StringIO()
        with tempfile.TemporaryDirectory() as tmp, contextlib.redirect_stdout(output), \
                patch.object(uc, 'recipes', return_value=prior), \
                patch.object(uc.c2_emu, 'compile_c', wraps=uc.c2_emu.compile_c) as compile_c:
            status = uc.main(ARGS + ['--profile', 'og', '--out', tmp, *extra])
            self.assertEqual(status, expected_status)
            compile_c.assert_called_once()
            folder, = Path(tmp).iterdir()
            report = read_json(folder / 'results.json')
            self.assertEqual(report['object_sha256'], sha256((folder / 'OUTPUT.OBJ').read_bytes()))
            self.assertEqual(len(report['rows']), 31)
            self.assertFalse(report['missing_admitted'])
            self.assertIn(report['comparison']['result'], output.getvalue())
            return report, output.getvalue()

    def test_bad_placement_still_locates_size_changes(self):
        report, text = self.pilot(1)
        self.assertEqual(report['comparison']['result'], 'RULED_OUT_MEMBER')
        self.assertEqual(report['code_bytes'], 8494)
        self.assertIn('Aligned opcodes 2601/4005', text)
        self.assertIn('_SimQueenA -68', text)
        rows = report['rows']
        self.assertEqual({r['name']: r['delta'] for r in rows if r['admitted'] and r['changed']},
                         {'_SimQueenA': -67, '_DoDigOutAntA': -20, '_DoReturnFoodAnt': -76})
        self.assertEqual(rows[0]['first']['row'], 2)

    def test_ob2_includes_private_data_and_selectors(self):
        report, text = self.pilot(0, '--extra', '/Ob2')
        self.assertEqual(report['object_sha256'], '8bce43c62f79c3e58ed20cd9f2951cfde865a28753707f378921c72c06b1fcd9')
        c = report['comparison']
        self.assertEqual(c['result'], 'STRONGLY_SUPPORTED_MEMBER')
        self.assertEqual((c['literal_equal'], c['literal_compared']), (8832, 8832))
        self.assertEqual((c['fixups_equal'], c['fixups_total']), (1285, 1285))
        self.assertEqual({p['segment']: p['length'] for p in c['contributions']},
                         {'SIMANT1_MODULE': 11598, '_DATA': 32, 'CONST': 80})
        self.assertIn('Aligned opcodes 4005/4005', text)
        self.assertFalse(any(r['changed'] or r['first'] for r in report['rows']))

    def test_profile_is_per_context_even_when_segment_is_shared(self):
        symbols = uc.mapsym.parse(uc.fixture('SIMANTW.SYM'))
        segment = 'SIMANT1_MODULE'
        source = b'/* void DoAntSimB(void) {} */ void DoAntSim(void) {}'
        profile, flags = uc.options(source, segment, None, None, symbols)
        self.assertEqual(profile, uc.profiles.resolve('_DoAntSim')['name'])
        self.assertEqual(flags, uc.profiles.profile_flags(profile, segment))
        with self.assertRaisesRegex(FormatError, 'infer'):
            uc.options(b'int no_such_function(void) {}', segment, None, None, symbols)
        with self.assertRaisesRegex(FormatError, 'unknown compiler profile'):
            uc.options(source, segment, 'invalid', None, symbols)

    def test_real_mismatch_stops_before_scoring(self):
        with patch.object(uc, 'emulate', return_value=b'one'), \
                patch.object(uc, 'authentic', return_value=b'two'), patch.object(uc, 'report') as score:
            with self.assertRaisesRegex(FormatError, 'objects differ'):
                uc.main(ARGS + ['--real'])
            score.assert_not_called()

    def test_equal_size_regressions_and_missing_peers(self):
        module = dict(publics=[dict(name='_DoSmells', segment=1, offset=0)], fixups=[dict(offset=6)],
                      segments=[{'name': 'SIMANT1_MODULE', 'length': 80, 'class': 'CODE'}])
        diff = dict(target_bytes=79, candidate_bytes=79, aligned_asm=[], exact_match=False,
                    opcode_matches=30, opcode_total=30)
        comparison = dict(result='NO_COMPLETE_MATCH', contributions=[
            dict(segment_index=1, divergences=[], fixups=[dict(offset=6, equal=False)])])
        with patch.object(uc.library_match, 'compare_member', return_value=comparison), \
                patch.object(uc.codegen_diff, 'diagnose', return_value=diff), \
                patch.object(uc, 'recipes', return_value={'_DoSmells': {}, '_FeedAnts': {}}):
            report = uc.report(module, uc.mapsym.parse(uc.fixture('SIMANTW.SYM')), 'SIMANT1_MODULE')
        self.assertTrue(report['rows'][0]['changed'])
        self.assertEqual(report['missing_admitted'], ['_FeedAnts'])


if __name__ == '__main__':
    unittest.main()
