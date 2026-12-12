from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from common import FormatError, ROOT, fixture
import image
import library_match as lm
import mapsym
import member_fill
import ne
import runtime_package
import sdk_cdata
import sdk_runtime


class SmallRanges(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.raw = fixture('SIMANTW.EXE')
        cls.exe = ne.parse(cls.raw)
        cls.sym = mapsym.parse(fixture('SIMANTW.SYM'))
        cls.imports = lm.import_symbols(ROOT / 'toolchain/sdk300/WLIB/LIBW.LIB')
        cls.modules = {r['module']['sha256']:r['module'] for r in lm._runtime_layout_modules()}
        cls.fp = sdk_runtime.parse(runtime_package.extract(
            'toolchain/sdk300/CLIB/LLIBFPW.LIB', 8, sdk_cdata.FIXUPS))

    def test_complete_common_and_chain_roles(self):
        measured = {}
        for digest in sdk_cdata.BUNDLE:
            mod = self.modules[digest]
            measured[digest] = mod, *image.regenerate(mod, self.raw, self.exe, self.sym, self.imports)
        _, cmp, placed = measured[sdk_cdata.FIXUPS]
        self.assertEqual((cmp['literal_equal'], cmp['fixups_equal']), (2, 3))
        self.assertEqual(sdk_cdata.fold(measured), {(10, 0xBE46), (10, 0xBE47)})
        self.assertEqual({off for (_, off), (_, chain) in placed.items() if chain},
                         {0xBE48, 0xBE49, 0xBE52, 0xBE53})
        placed[10, 0xBE46] = 1, False
        with self.assertRaises(FormatError):
            sdk_cdata.fold(measured)
        del measured[sdk_cdata.START]
        with self.assertRaises(FormatError):
            sdk_cdata.fold(measured)

    def test_reject_changed_pointer_and_loader(self):
        for off in range(0xBE4A, 0xBE52):
            raw = bytearray(self.raw)
            raw[self.exe['segments'][9]['file_offset'] + off] ^= 1
            with self.assertRaises(FormatError):
                image.regenerate(self.fp, raw, self.exe, self.sym, self.imports)
        exe = deepcopy(self.exe)
        imp, = [r for r in exe['segments'][9]['relocations'] if 0xBE48 in r['sites']]
        imp['target']['ordinal'] += 1
        with self.assertRaises(FormatError):
            image.regenerate(self.fp, self.raw, exe, self.sym, self.imports)
        with self.assertRaises(FormatError):
            image.regenerate(self.fp, self.raw, self.exe, self.sym, dict(self.imports, __fpmath={}))

    def test_reject_changed_records_and_absolute(self):
        fp = deepcopy(self.fp)
        fp['fixups'][1]['frame_index'] += 1
        with self.assertRaises(FormatError):
            image.regenerate(fp, self.raw, self.exe, self.sym, self.imports)
        sym = deepcopy(self.sym)
        value, = [r for r in sym['absolute_symbols'] if r['name'] == '__fptaskdata']
        value['offset'] = 0
        with self.assertRaises(FormatError):
            image.regenerate(self.fp, self.raw, self.exe, sym, self.imports)

    def test_file_backed_private_holes(self):
        mod, = [m for m in self.modules.values() if m['name'].lower().endswith('\\cfout.asm')]
        cmp, _ = image.regenerate(mod, self.raw, self.exe, self.sym, self.imports)
        def trial(raw=self.raw, exe=self.exe):
            return list(member_fill.candidates(mod, cmp, raw, exe, self.sym))
        self.assertEqual(trial(), [(10, 0xB15C, 0xB181)])
        raw = bytearray(self.raw)
        raw[self.exe['segments'][9]['file_offset'] + 0xB180] = 1
        with self.assertRaises(FormatError):
            trial(raw)
        exe = deepcopy(self.exe)
        exe['segments'][9]['relocations'].append(dict(sites=[0xB15B], width=2))
        with self.assertRaises(FormatError):
            trial(exe=exe)
        cmp['private_constraint_placements'] = []
        with self.assertRaises(FormatError):
            trial()

    def test_no_inferred_external_alignment_or_double_reservation(self):
        self.assertEqual(list(member_fill.gaps(5, [[0, 5]])), [])
        self.assertEqual(list(member_fill.gaps(5, [[1, 2], [3, 5]])), [(0, 1), (2, 3)])
        with self.assertRaises(FormatError):
            list(member_fill.gaps(6, [[1, 4], [3, 5]]))
        with self.assertRaises(FormatError):
            member_fill.check_exclusive(10, 3, 5, [(10, 0, 6), (10, 4, 7)])
