import copy
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from common import FormatError, ROOT, identity, read_json, write_json, fixture, sha256
import omf
import whole_link
import zi_batch as batch
import unit_check


class BatchTests(unittest.TestCase):
    def test_isolate_bad_row_and_retest_union(self):
        rows=[dict(source=str(i)) for i in range(8)]
        errors={}
        def gate(selection):
            if rows[2] in selection or rows[7] in selection:
                raise FormatError('bad unit')
            return [r['source'] for r in selection]
        self.assertEqual(batch.bisect(rows,gate,errors),list('013456'))
        self.assertEqual(set(errors),{'2','7'})
        calls=[]
        self.assertEqual(batch.bisect(rows,lambda v:calls.append(v) or 1,{}),1)
        self.assertEqual(calls,[rows])
        def broken(selection):
            raise FormatError('environment')
        with self.assertRaises(FormatError):
            batch.bisect(rows,broken,{})

    def test_cross_unit_conflict(self):
        rows=[dict(source=str(i)) for i in range(5)]
        def gate(selection):
            if rows[0] in selection and rows[4] in selection:
                raise FormatError('conflict')
            return selection
        self.assertEqual(batch.bisect(rows,gate,{}),rows[:4])

    def test_prepared_rollback_and_unrelated_change(self):
        with tempfile.TemporaryDirectory() as temp:
            root=Path(temp).resolve()
            cache=root/'build/zi-batch'
            old=cache/'backup/0'
            old.parent.mkdir(parents=True)
            old.write_bytes(b'old')
            live=root/batch.REC
            live.parent.mkdir()
            live.write_bytes(b'new')
            j=cache/'transaction.json'
            write_json(j,dict(status='PREPARED',entries=[
                dict(path=batch.REC,old=identity(old),new=identity(live))]))
            with patch.object(batch,'ROOT',root),patch.object(batch,'CACHE',cache):
                live.write_bytes(b'edited')
                with self.assertRaises(FormatError):
                    batch.rollback()
                self.assertEqual(live.read_bytes(),b'edited')
                live.write_bytes(b'new')
                batch.rollback()
                batch.rollback()
                self.assertEqual(live.read_bytes(),b'old')
                self.assertEqual(read_json(j)['status'],'ROLLED_BACK')

    def test_no_hidden_debt_movement(self):
        r=dict(status='HYBRID_EXACT',owned={},debt={'DATA':1},claim_conflicts={'bytes':0},
               image_sha256='match',intervals=[dict(start=1,end=2,lane='DATA')])
        self.assertNotEqual(batch.coverage(r),batch.coverage(
            dict(r,intervals=[dict(start=2,end=3,lane='DATA')])))
        with self.assertRaises(FormatError):
            batch.coverage(dict(r,claim_conflicts={'bytes':1}))

    def test_runtime_changes_are_distinguishable(self):
        data=(ROOT/'evidence/experiments/units/simant1_2D4E/source.c').read_bytes()
        m=omf.parse(unit_check.emulate(data,batch.fresh_flags(dict(segment='SIMANT1_MODULE'))))
        for seq,k in [('segments','length'),('publics','offset'),('fixups','displacement')]:
            bad=copy.deepcopy(m)
            bad[seq][0][k]+=1
            self.assertNotEqual(batch.load_view(m),batch.load_view(bad))
        m2=copy.deepcopy(m)
        m2['fixups'].reverse()
        self.assertEqual(batch.load_view(m),batch.load_view(m2))

    def test_record_every_changed_byte(self):
        src=fixture('SIMANTW.EXE')
        data=bytearray(src)
        import ne
        s=ne.parse(src)['segments'][0]
        r=next(r for r in s['relocations'] if not r['additive'])
        data[s['file_offset']+r['sites'][0]]^=1
        data[r['file_offset']+2]^=1
        with patch.object(whole_link.ne,'parse',return_value=ne.parse(src)):
            report=whole_link.residuals(src,data)
        self.assertEqual(report['by_kind'],{'chain':1,'table':1})
        self.assertEqual(len(report['residuals']),2)

    def test_lexical_block_patches(self):
        src,=(ROOT/'src/recovered').glob('tu_gr_150E_457A_WindowsMe*.c')
        flags=batch.fresh_flags(dict(segment='GR_MODULE'))
        data=unit_check.emulate(src.read_bytes(),flags)
        m=omf.parse(data)
        self.assertEqual(m['codeview']['block_patches'],[(3264,125),(3297,84)])
        buf=bytearray(data)
        i=0
        while i<len(buf):
            end=i+3+int.from_bytes(buf[i+1:i+3],'little')
            if buf[i]==0xa0 and buf[i+3:i+6]==bytes([5,192,12]):
                buf[i+4]+=1
                buf[end-1]=(-sum(buf[i:end-1]))&255
                with self.assertRaises(FormatError):
                    omf.parse(buf)
                return
            i=end
        self.fail('missing short block patch')


    def test_variant_cannot_reuse_or_hide_a_sibling(self):
        names=['a','b']
        m=dict(game_objects=[dict(symbol=n,identity=dict(sha256='x')) for n in names],runtime_objects=[])
        ledger=dict(targets={n:{} for n in names})
        recipe=dict(variant='src/whole/M1.c',publics=['a'])
        slots={'M1.OBJ':recipe}
        with self.assertRaises(FormatError):
            whole_link.resolve(dict(slots=slots),m,ledger)
        recipe['publics']=names
        selected,issues=whole_link.resolve(dict(slots=slots),m,ledger)
        self.assertFalse(any(issues.values()))
        slots['M2.OBJ']=dict(public='b',count=2)
        with self.assertRaises(FormatError):
            whole_link.resolve(dict(slots=slots),m,ledger)

    def test_real_recipe_override_is_limited_to_its_admitted_symbols(self):
        import compiler_profiles
        cat=copy.deepcopy(compiler_profiles.catalog())
        symbol='receipt_unit_only'
        cat.setdefault('active_zi',{})[symbol]='proof'
        self.assertEqual(compiler_profiles.resolve(symbol,cat)['name'],'unit-zi')
        self.assertEqual(compiler_profiles.resolve(symbol,cat,historical=True)['name'],cat['default_profile'])
        with self.assertRaises(FormatError):
            batch.validate_assignments(cat,{})
