"""Negative controls use real SDK records and the pinned NE and MAPSYM."""
import copy
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from common import ROOT, FormatError, fixture, identity
import image
import library_match as lm
import mapsym
import ne
import omf
import runtime_package as package
import sdk_messages
import sdk_runtime


def member(spec):
    library, index, digest = spec
    return package.extract('toolchain/sdk300/CLIB/' + library + '.LIB', index, digest)


class PackageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.raw = fixture('SIMANTW.EXE')
        cls.exe = ne.parse(cls.raw)
        cls.symbols = mapsym.parse(fixture('SIMANTW.SYM'))
        cls.imports = lm.import_symbols(ROOT / 'toolchain/sdk300/WLIB/LIBW.LIB')

    def test_only_the_six_original_helper_streams(self):
        self.assertEqual(set(sdk_runtime.OVERLAYS), {p[2] for p in package.PLAN['returns']})
        for spec in package.PLAN['returns']:
            with self.subTest(spec=spec):
                data = member(spec)
                mod = sdk_runtime.parse(data)
                code = bytes.fromhex(mod['segments'][0]['data_hex'])
                offsets, pop = sdk_runtime.OVERLAYS[spec[2]]
                self.assertEqual(len(offsets), 2 if spec[1] == 9 else 1)
                for off in offsets:
                    self.assertEqual(code[off:off+3], bytes([0xca, 6 if spec[1] == 14 else 8, 0]))
                result, _ = image.regenerate(mod, self.raw, self.exe, self.symbols, self.imports)
                self.assertFalse(result['issues'])
                with patch.dict(sdk_runtime.OVERLAYS, {}, clear=True):
                    with self.assertRaisesRegex(FormatError, 'overlapping OMF data'):
                        sdk_runtime.parse(data)
                for wrong in [(offsets, pop+2), ((offsets[-1]+1,), pop)]:
                    with patch.dict(sdk_runtime.OVERLAYS, {spec[2]: wrong}):
                        with self.assertRaises(FormatError):
                            sdk_runtime.parse(data)

    def test_unrelated_stream_uses_standard_reader_and_pin(self):
        lib, i, digest = package.PLAN['clean'][0]
        data = member((lib, i, digest))
        self.assertEqual(sdk_runtime.parse(data), omf.parse(data))
        with self.assertRaises(FormatError):
            member((lib, i+1, digest))

    def test_caption_needs_all_members_and_real_common_pad(self):
        measured, new = {}, {}
        for spec in package.PLAN['messages']:
            mod = omf.parse(member(spec))
            cmp, placed = image.regenerate(mod, self.raw, self.exe, self.symbols, self.imports)
            measured[spec[2]] = (mod, cmp, placed)
            new.update(placed)
        ledger = dict(targets={})
        sdk_messages.preserve_tail({}, ledger, sdk_messages.old_bytes(), new)
        def fold():
            return sdk_messages.fold(measured, self.symbols, ledger)
        cuts, suffix = fold()
        self.assertEqual(sum(map(len, cuts.values())), 4)
        self.assertEqual(set(suffix), sdk_messages.TAIL)
        with patch.dict(ledger['targets'], {'__caption': {}}), self.assertRaises(FormatError):
            fold()
        mod, _, placed = measured[sdk_messages.BUNDLE[0]]
        pad, = [s for s in mod['segments'] if s['name'] == 'PAD']
        for field in [dict(combine=2), dict(data_hex='ff00')]:
            with patch.dict(pad, field), self.assertRaises(FormatError):
                fold()
        with patch.dict(placed, {(10, 0xca5b): (255, True)}), self.assertRaises(FormatError):
            fold()
        measured.pop(sdk_messages.BUNDLE[-1])
        with self.assertRaises(FormatError):
            fold()

    def compare(self, mod, raw=None, exe=None):
        return lm.compare_member(mod, raw or self.raw, exe or self.exe,
                                 self.symbols, self.imports, allow_data=True)

    def wrong_selector(self, at):
        exe = copy.deepcopy(self.exe)
        rel, = [r for r in exe['segments'][9]['relocations'] if at in r['sites']]
        rel['additive'] = True
        return exe

    def test_syserr_needs_two_anchors_and_exact_pointers(self):
        mod = omf.parse(member(package.PLAN['syserr'][0]))
        result = self.compare(mod)
        self.assertEqual((result['literal_equal'], result['fixups_equal']), (310, 38))
        self.assertFalse(result['issues'])
        def refused(**kwargs):
            result = self.compare(mod, **kwargs)
            self.assertTrue(result is None or result['issues'])
        refused(exe=self.wrong_selector(0xaf6e))
        raw = bytearray(self.raw)
        raw[self.exe['segments'][9]['file_offset']+0xaf6c] ^= 1
        refused(raw=raw)
        with patch.dict(mod, dict(publics=mod['publics'][:1])):
            refused()
        with patch.dict(mod, dict(sha256='0'*64)):
            refused()
        with patch.dict(mod['fixups'][0], dict(displacement=1)):
            refused()
        with patch.dict(mod, dict(fixups=mod['fixups']+[mod['fixups'][0]])):
            refused()

    def test_joint_vectors_reject_wrong_slot_or_selector(self):
        for spec in package.PLAN['vectors']:
            mod = omf.parse(member(spec))
            result = self.compare(mod)
            self.assertFalse(result['issues'])
            self.assertTrue(result['sdk_vector_layout'])
            for pos in (0xb006, 0xbe54, 0xbe58, 0xbe5c):
                raw = bytearray(self.raw)
                raw[self.exe['segments'][9]['file_offset']+pos] ^= 1
                self.assertTrue(self.compare(mod, raw=raw)['issues'])
                self.assertTrue(self.compare(mod, exe=self.wrong_selector(pos+2))['issues'])

    def test_unrelated_selector_overlap_is_rejected(self):
        path = 'toolchain/sdk300/CLIB/LLIBCW.LIB'
        row = dict(object=path, identity=identity(ROOT / path))
        positions = {(10, 4): (0, True)}
        with patch.object(omf, 'parse', return_value={}), \
                patch.object(image, 'regenerate', return_value=({}, positions)):
            with self.assertRaisesRegex(FormatError, 'selector overlap'):
                package.guard_chains([row], {}, positions, None, None, None, None)
            package.guard_chains([row], positions, positions, None, None, None, None)

    def test_self_exclusion_requires_authenticated_row_and_extent(self):
        path = 'toolchain/sdk300/CLIB/LLIBCW.LIB'
        pin = identity(ROOT / path)
        row = dict(member='self', object=path, identity=pin, member_sha256=pin['sha256'])
        layout = (dict(runtime_objects=[row]), None, dict(members=[row]), None)
        mod = dict(name='self', sha256=pin['sha256'])
        part = dict(segment='_DATA', original_segment=10, original_offset=3, length=5)
        with patch.object(lm, '_VERIFIED_RUNTIME_LAYOUT', layout):
            self.assertTrue(lm._strgtod_self(row, mod, part, 3, 8))
            self.assertFalse(lm._strgtod_self(row, mod, part, 3, 9))
            self.assertFalse(lm._strgtod_self(dict(row, object='other'), mod, part, 3, 8))
