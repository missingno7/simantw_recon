"""MSC 7.00 optimized CodeView controls and malicious metadata cases."""
import os
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from common import ROOT, FormatError, fixture, sha256
import compiler_profiles as profiles
import integrate
import mapsym
import omf
import unit_check


def record(kind, body):
    head = bytes([kind]) + (len(body)+1).to_bytes(2, 'little') + body
    return head + bytes([-sum(head) & 255])


class CodeView(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.seg = 'SIMANT1_MODULE'
        cls.flags = profiles.profile_flags('unit-zi', cls.seg)
        source = ROOT / 'evidence/experiments/units/simant1_2D4E/source.c'
        cls.data = unit_check.emulate(source.read_bytes(), cls.flags)
        cls.module = omf.parse(cls.data)
        cls.symbols = mapsym.parse(fixture('SIMANTW.SYM'))

    def test_control(self):
        self.assertEqual(self.flags, '/AL /G2 /Gs /Oegilwz /Ob2 /GA /Zi /NTSIMANT1_MODULE'.split())
        self.assertEqual(profiles.identify_profile(self.flags), ('unit-zi', self.seg))
        self.assertEqual(sha256(self.data), 'ce381145f822e6cef380e357570791b7f279843a375a98bf49393d615b3a9685')
        result = unit_check.report(self.module, self.symbols, self.seg)['comparison']
        self.assertIn(result['result'], profiles.GOOD)
        self.assertEqual((result['literal_equal'], result['fixups_equal']), (7492, 950))
        self.assertEqual(len(result['codeview']['repairs']), 30)
        self.assertEqual(len(self.module['debug_sections']), 2)
        self.assertEqual(len(self.module['debug_fixups']), result['codeview']['fixups'])
        self.assertTrue(result['codeview']['lines'])

    def changed(self, kind, edit, select=lambda b: True):
        for pos, k, body, checksum in omf.records(self.data):
            if k == kind and select(body):
                return self.data[:pos] + record(k, edit(body)) + self.data[pos+len(body)+4:]
        self.fail('missing record')

    def test_debug_holes_malformed_records_width_and_line_bounds(self):
        for stream in (
            self.changed(0x99, lambda b: b'\x29'+b[1:]),
            self.changed(0xa1, lambda b: b[:1]+b'\xff'*4+b[5:]),
            self.changed(0xa1, lambda b: b'\x01'+b[1:]),
            self.changed(0xa1, lambda b: b[:5]+b[6:]),
            self.changed(0xa1, lambda b: b[:9]+b'\xff\xff'+b[11:], lambda b: b[1:5]==bytes(4) and len(b)>11),
            self.changed(0x94, lambda b: b[:-2]+b'\xff\xff'),
            self.changed(0x88, lambda b: b[:-1]+b'X', lambda b: b.endswith(b'CV')),
        ):
            with self.assertRaises(FormatError):
                omf.parse(stream)

    def test_no_runtime_reference_to_metadata(self):
        idx = self.module['debug_sections'][0]['index']
        for stream in (
            self.changed(0x9a, lambda b: b+b'\xff'+bytes([idx])),
            self.changed(0x90, lambda b: b[:1]+bytes([idx])+b[2:]),
            self.changed(0xa0, lambda b: bytes([idx])+b[1:]),
        ):
            with self.assertRaises(FormatError):
                omf.parse(stream)
        for pos, kind, body, _ in omf.records(self.data):
            if kind==0xa0 and body[0]==1 and len(body)>8:
                cut=pos+len(body)+4
                for extra in [record(0x9c, b'\xc4\x00\x54'+bytes([idx])),
                              record(0xb2, bytes([idx])+b'\0'*5)]:
                    with self.assertRaises(FormatError):
                        omf.parse(self.data[:cut]+extra+self.data[cut:])
                break
        else:
            self.fail('no runtime LEDATA')

    def test_rewrite_must_preserve_name_and_runtime_literals_still_matter(self):
        loc = self.module['codeview']['repairs'][0]['offset']
        def corrupt(b):
            return b[:34]+bytes([b[34]^1])+b[35:]
        with self.assertRaises(FormatError):
            omf.parse(self.changed(0xa1, corrupt, lambda b: int.from_bytes(b[1:5],'little')==loc))
        bad = self.changed(0xa0, lambda b: b[:3]+bytes([b[3]^1])+b[4:], lambda b: b[0]==1)
        result = unit_check.report(omf.parse(bad), self.symbols, self.seg)['comparison']
        self.assertNotIn(result['result'], profiles.GOOD)

    def test_rebind_preserves_old_witness_ranges_and_rejects_reuse(self):
        prior = dict(source='x', donor='data', receiver='a', initialized=[[10, 4, 8]], retained_prefix=[])
        ledger = dict(unit_transfers=[prior])
        updated, audit = integrate.rebind(ledger, 'a', 'b')
        self.assertEqual(audit, [dict(prior, receiver='b')])
        self.assertEqual(updated['unit_transfers'], audit)
        self.assertEqual(ledger['unit_transfers'][0]['receiver'], 'a')
        for old, new in [('data','b'), ('a','a'), ('a','data'), ('b','a')]:
            with self.assertRaises(FormatError):
                integrate.rebind(ledger, old, new)

    def test_logical_group_requires_exact_digest_and_context(self):
        digest='782b39a38e3f4b49d0c2928f4ce237b3e8332094dcb0f82c96a9b1a9d9675b24'
        profiles.check_logical_group(digest, 'antedit:A4BC', 'ANTEDIT_MODULE', 'FILES')
        for change in [('0'*64, 'antedit:A4BC', 'ANTEDIT_MODULE', 'FILES'),
                       (digest, 'antedit:8E56', 'ANTEDIT_MODULE', 'FILES'),
                       (digest, 'antedit:A4BC', 'ANTEDIT_MODULE', 'MEDIA')]:
            with self.assertRaises(FormatError):
                profiles.check_logical_group(*change)

    def test_worker_objects(self):
        # If requested, require all four private z-worker deliveries and
        # regenerate their full streams with the stock DOSBox compiler.
        if not os.environ.get('SIMANT_ZI_WORKER_TESTS'):
            return
        for source, seg, digest, literals, fixups in (
            ('z-seg1/M0', 'SIMANT_MODULE', '1ef9bbb62734941f1bdab6279f17b77246d94c5b0e60bc9fc793e93ccc8b29df', 14999, 1860),
            ('z-seg2/anim', 'MEDIA', '72bf044ceff63ecca6141661796ae2e04d4c81830effc1c53c66b752d8397e91', 4718, 137),
            ('z-seg3/yard_window', 'FILES', '782b39a38e3f4b49d0c2928f4ce237b3e8332094dcb0f82c96a9b1a9d9675b24', 5556, 849),
            ('z-seg47/M199', 'UTILITY', 'e3c1a9dd4098d0f3c0a83faee2993dfcd09e03626e8aeaf81336a6f8e67e05af', 2528, 174),
        ):
            with self.subTest(source=source):
                data = (ROOT / 'build/workers' / (source+'.c')).read_bytes()
                flags = profiles.profile_flags('unit-zi', seg)
                pilot = unit_check.emulate(data, flags)
                self.assertEqual(sha256(pilot), digest)
                self.assertEqual(unit_check.authentic(data, flags, ROOT/'build'), pilot)
                cmp = unit_check.report(omf.parse(pilot), self.symbols, seg)['comparison']
                self.assertIn(cmp['result'], profiles.GOOD)
                self.assertEqual((cmp['literal_equal'],cmp['fixups_equal']), (literals,fixups))

                if source == 'z-seg1/M0':
                    # The old profile ties public addresses but misses ten BP operands.
                    plain = unit_check.emulate(data,profiles.profile_flags('unit',seg))
                    self.assertEqual(sha256(plain),'c42123c154de7d201d3cbdd7e7e80188bd0439e4d6ba737211a5d17acdeb642b')
                    result = dict(result='NO_COMPLETE_MATCH', control_object_hex=plain.hex(),
                                  dosbox_sha256=sha256(plain), c2_emu_sha256=sha256(plain))
                    group = profiles.unit_context('simant:0000','simant:01B6')
                    def check():
                        return profiles.refuted_unit_control(result,seg,group['publics'],replay_code=True)
                    self.assertTrue(check())
                    result['dosbox_sha256']='0'*64
                    self.assertFalse(check())
                    result.update(dosbox_sha256=digest, c2_emu_sha256=digest, control_object_hex=pilot.hex())
                    self.assertFalse(check())
