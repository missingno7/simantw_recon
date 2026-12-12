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

    def test_every_bound_byte_matters(self):
        import ne
        raw=wb.fixture('SIMANTW.EXE')
        good=dict(wb.link.compare(raw,raw),**wb.link.residuals(raw,raw))
        wb.require_exact(raw,good)
        first=ne.parse(raw)['segments'][2]['file_offset']+0xa2b7
        for offset in (0,first,first+4,len(raw)-1):
            changed=bytearray(raw)
            changed[offset]^=1
            with self.assertRaises(FormatError):
                wb.require_exact(bytes(changed),good)
        for changed in (raw[:-1],raw+b'x'):
            with self.assertRaises(FormatError):
                wb.require_exact(changed,good)

    def test_reject_stale_difference_receipt(self):
        raw=wb.fixture('SIMANTW.EXE')
        good=dict(wb.link.compare(raw,raw),**wb.link.residuals(raw,raw))
        for key,value in [('sha256','0'*64),('same_layout_and_relocations',False),
                          ('by_kind',{'ordinary':12}),('different_bytes',12),
                          ('residuals',[dict(segment=3,offset=0xa2b7)])]:
            with self.assertRaises(FormatError):
                wb.require_exact(raw,dict(good,**{key:value}))

    def test_no_save_member_exception(self):
        c=dict(scaffold_segments=[],helper_stand_in_calls=[],issues=[],result='STRONGLY_SUPPORTED_MEMBER',
               literal_compared=6828,literal_equal=6828,fixups_equal=726,fixups_total=726)
        wb.strict(c,'M87.OBJ')
        for change in (dict(result='NO_COMPLETE_MATCH'),dict(issues=['FILES literal bytes differ']),
                       dict(literal_equal=6816),dict(fixups_equal=725),dict(scaffold_segments=['FILES'])):
            with self.assertRaises(FormatError):
                wb.strict(dict(c,**change),'M87.OBJ')

    def test_save_steering_and_both_members(self):
        proof=wb.installed()
        if proof is None:
            return
        from common import recipes
        bank=recipes()
        spec=read_json(wb.SPEC)['M87.OBJ']
        src=wb.ROOT/spec['source']
        assignment=compiler_profiles.resolve('_SaveGame')
        self.assertEqual(assignment['name'],'unit-zi')
        self.assertEqual(assignment['context'],'antedit:8E56-9248')
        unit=bank['_SaveGame']['unit']
        names=[name for name,r in bank.items() if r.get('unit')==unit]
        self.assertEqual(len(names),12)
        provenance=read_json(wb.ROOT/'evidence/recovery/provenance.json')['entries']
        self.assertEqual(spec['steering'],proof['compiled']['M87.OBJ']['steering'])
        for name in names:
            self.assertEqual(bank[name]['comparison'],'member')
            self.assertEqual((wb.ROOT/bank[name]['source']).read_bytes(),src.read_bytes())
            self.assertEqual(provenance[name]['provenance'],'EXACT_STEERED')
            self.assertEqual([provenance[name]['steering']],spec['steering'])

    def test_code_commons_are_scoped(self):
        row=dict(name='_RxTab',count=100,element_size=1,kind=97,local=False)
        wb.check_code_commons('M213.OBJ',[row])
        for rows in ([],[row,row],[dict(row,count=50)],[dict(row,name='_RyTab')],
                     [dict(row,kind=98)],[dict(row,local=True)]):
            with self.assertRaises(FormatError):
                wb.check_code_commons('M213.OBJ',rows)

    def test_only_one_complete_recipe(self):
        slots=read_json(wb.link.SPEC)['slots']
        sources=read_json(wb.SPEC)
        self.assertNotIn('Mb199.OBJ',slots)
        self.assertNotIn('M333.OBJ',slots)
        self.assertIn('M200.OBJ',wb.TABLES)
        self.assertEqual(len(slots),299)
        self.assertEqual(len(sources),90)
        self.assertEqual([k for k in slots if 'source' in slots[k]],list(sources))
        self.assertTrue(all(set(r) in ({'source'},{'admitted'}) for r in slots.values()))
        self.assertFalse(any('M%d.OBJ'%k in slots for k in [*range(42,61),349,350]))
        for k in [0,6,10,33,36,73,88,224,226,227,231,241,250,252]:
            self.assertIn('LEDATA record cut under /Zi',sources['M%d.OBJ'%k]['steering'][0])

    def test_active_graph(self):
        proof=wb.installed()
        if proof is None:
            return
        self.assertEqual(proof['layout']['owned_static_bss'],{'M199.OBJ':[10,0xcb72,0xcbf2]})
        for key,count in [('M199.OBJ',174),('M200.OBJ',119)]:
            v=proof['compiled'][key]['verification']
            self.assertEqual((v['issues'],v['fixups_equal'],v['fixups_total']),([],count,count))
        for key,expected in wb.CODE_COMMONS.items():
            v=proof['compiled'][key]['verification']
            self.assertEqual(v['result'],'STRONGLY_SUPPORTED_MEMBER')
            for name,size in expected.items():
                slot,sg,off,end=proof['layout']['commons'][name]
                self.assertEqual((slot,sg,end-off),(key,9,size))
        self.assertEqual(len(proof['layout']['commons']),434)
        self.assertEqual(set(proof['layout']['unattributed_static_bss']),set(wb.BSS))
        self.assertEqual(proof['compiled']['M87.OBJ']['verification']['result'],'STRONGLY_SUPPORTED_MEMBER')
        self.assertEqual(proof['resources']['table']['size'],722)
        self.assertTrue(proof['whole_executable_build'])
        self.assertEqual(proof['open'],[])
        self.assertEqual(proof['natural']['different_bytes'],0)
        for slot,count in [('M61.OBJ',20),('M247.OBJ',3),('M243.OBJ',1)]:
            self.assertEqual(sum(slot in row['to'].values() for row in proof['replaces'].values()),count)
