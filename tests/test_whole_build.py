"""Whole-recipe regression and rejection tests."""
import copy
from pathlib import Path
import sys
import unittest

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
import whole_build as wb
from common import FormatError,read_json
import compiler_profiles


class FinalBuild(unittest.TestCase):
    def test_scoped_profile(self):
        cat=copy.deepcopy(compiler_profiles.catalog())
        self.assertIn('pack6-zi',cat['other_compilers'])
        cat['other_compilers']['pack6-zi']['flags'].remove('/Zi')
        with self.assertRaises(FormatError):
            compiler_profiles.validate(cat)

    def test_reject_different_table_object(self):
        for slot in wb.TABLES.union(wb.FAR):
            with self.assertRaises(FormatError):
                wb.map_evidence(slot,dict(sha256='0'*64),{})

    def test_pinned_residue(self):
        good=dict(sha256=wb.NATURAL,same_layout_and_relocations=True,different_bytes=12,
                  by_kind={'ordinary':12},residuals=[dict(segment=3,offset=o) for o in wb.DIFF])
        wb.exact_except_save(good)
        for key,value in [('sha256','0'*64),('same_layout_and_relocations',False),
                          ('by_kind',{'chain':12}),('different_bytes',11),
                          ('residuals',good['residuals'][:-1]+[dict(segment=3,offset=0xa23e)])]:
            with self.assertRaises(FormatError):
                wb.exact_except_save(dict(good,**{key:value}))

    def test_no_save_credit_or_fixup_exception(self):
        code=dict(segment='FILES',original_segment=3,original_offset=0x8e56,length=5734,
                  initialized_ranges=[[0,5734]],divergences=[i-0x8e56 for i in wb.DIFF])
        c=dict(contributions=[code],result='NO_COMPLETE_MATCH',issues=['FILES literal bytes differ'],
               literal_compared=6828,literal_equal=6816,fixups_equal=726,fixups_total=726,
               publics=list(wb.SAVE)+['_SaveGame'])
        self.assertEqual(set(wb.check_save(c)),wb.SAVE)
        for mutation in [dict(fixups_equal=725),dict(publics=['_SaveGame']),
                         dict(contributions=[dict(code,divergences=[0]*12)])]:
            with self.assertRaises(FormatError):
                wb.check_save(dict(c,**mutation))

    def test_only_one_complete_recipe(self):
        slots=read_json(wb.link.SPEC)['slots']
        sources=read_json(wb.SPEC)
        self.assertEqual(len(slots),301)
        self.assertEqual(len(sources),89)
        self.assertEqual([k for k in slots if 'source' in slots[k]],list(sources))
        self.assertTrue(all(set(r) in ({'source'},{'admitted'}) for r in slots.values()))
        self.assertFalse(any('M%d.OBJ'%k in slots for k in [*range(42,61),349,350]))
        for k in [0,6,10,33,36,73,88,224,226,227,231,241,250,252]:
            self.assertIn('LEDATA record cut under /Zi',sources['M%d.OBJ'%k]['steering'][0])

    def test_active_graph(self):
        proof=wb.installed()
        if proof is None:
            return
        self.assertEqual(len(proof['layout']['commons']),434)
        self.assertEqual(set(proof['layout']['unattributed_static_bss']),set(wb.BSS))
        self.assertEqual(proof['compiled']['M87.OBJ']['verification']['result'],'NO_COMPLETE_MATCH')
        self.assertEqual(proof['resources']['table']['size'],722)
        self.assertFalse(proof['whole_executable_build'])
        for slot,count in [('M61.OBJ',20),('M247.OBJ',3),('M243.OBJ',1)]:
            self.assertEqual(sum(slot in row['to'].values() for row in proof['replaces'].values()),count)
