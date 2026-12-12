"""Synthetic objects exercise the full compare_member path, including LOC3."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from common import FormatError
import library_match
from private_far import check_owners


def segment(index, name, kind, data, prefix=0):
    return dict(index=index, name=name, length=len(data), acbp=0x68, overlay='',
                data_hex=data.hex(), initialized_ranges=[[prefix, len(data)]], **{'class': kind})


def fix(src, off, loc, dst, group=False):
    return dict(segment=src, offset=off, location_type=loc, target_index=dst,
                target_method=0, width=4 if loc == 3 else 2, self_relative=False,
                frame_method=1 if group else 5, frame_index=1 if group else None, displacement=0)


def selector(at, target=8):
    return dict(sites=[at], width=2, source_type=2, additive=False,
                target=dict(kind='internal', segment=target, offset=0))


class Placement(unittest.TestCase):
    def setUp(self):
        self.raw = bytearray(640)
        self.raw[:8] = bytes.fromhex('1000 1200 ffff 0400')
        self.image = dict(segments=[dict(kind='CODE' if i == 0 else 'DATA', file_offset=i*64,
                                         logical_size=64, relocations=[]) for i in range(10)])
        self.sym = dict(absolute_symbols=[], segments=[
            dict(name='SIMANT_DATA_GROUP' if i == 8 else 'G%d' % i, number=i, symbols=[])
            for i in range(1, 11)])
        self.sym['segments'][0]['symbols'] = [dict(name='_start', offset=0)]
        self.sym['segments'][9]['symbols'] = [dict(name='_strings', offset=8)]
        self.code, self.far, self.pool = [self.image['segments'][i]['relocations'] for i in (0, 7, 9)]
        self.code.append(selector(4))
        self.pool.append(selector(4))
        self.far.append(selector(20, 10))
        self.raw[7*64+18] = 8
        self.module = dict(name='unit', externals=[], groups=[dict(name='DGROUP', segments=[2, 4])],
                           publics=[dict(name='_start', segment=1, offset=0),
                                    dict(name='_strings', segment=4, offset=0)],
                           segments=[segment(1, 'G1', 'CODE', bytes.fromhex('0000 0200 0000 0000')),
                                     segment(2, 'CONST', 'CONST', bytes(2)),
                                     segment(3, 'ANY3_DATA', 'FAR_DATA', bytes(8), 2),
                                     segment(4, '_DATA', 'DATA', bytes(2))],
                           fixups=[fix(1, 0, 1, 3), fix(1, 2, 1, 3), fix(1, 4, 2, 3),
                                   fix(1, 6, 1, 2, True), fix(2, 0, 2, 3), fix(3, 2, 3, 4, True)])

    def compare(self):
        return library_match.compare_member(self.module, self.raw, self.image, self.sym, {})

    def anchor_table(self):
        self.module['publics'].append(dict(name='_versionStr', segment=3, offset=2))
        self.sym['segments'][7]['symbols'].append(dict(name='_versionStr', offset=18))

    def test_public_dgroup_pointer(self):
        self.anchor_table()
        result = self.compare()
        self.assertEqual(result['issues'], [])
        self.assertEqual(result['fixups_equal'], 6)
        self.assertNotIn('private_far_evidence', result)

    def test_public_pointer_needs_independent_words_and_anchor(self):
        for name, change in [
            ('wrong group', lambda: self.module['groups'][0].update(segments=[2])),
            ('not at public', lambda: (self.module['publics'][-1].update(offset=1),
                                       self.sym['segments'][7]['symbols'][-1].update(offset=17))),
            ('self relative', lambda: self.module['fixups'][-1].update(self_relative=True)),
            ('high word', lambda: self.module['segments'][2].update(data_hex='0000000001000000')),
            ('low word', lambda: self.raw.__setitem__(7*64+18, 9)),
            ('uninitialized target', lambda: self.module['segments'][3].update(initialized_ranges=[[1, 2]])),
            ('missing', lambda: self.far.clear()),
            ('additive', lambda: self.far[0].update(additive=True)),
            ('selector', lambda: self.far[0]['target'].update(segment=9)),
            ('selector offset', lambda: self.far[0]['target'].update(offset=1)),
            ('duplicate', lambda: self.far.append(selector(20, 10))),
            ('overlap', lambda: self.far.append(selector(17, 10))),
            ('duplicate fixup', lambda: self.module['fixups'].append(fix(3, 2, 3, 4, True))),
        ]:
            with self.subTest(name=name):
                self.setUp()
                self.anchor_table()
                change()
                self.assertIn('ANY3_DATA unresolved/mismatched fixup at 0x2', self.compare()['issues'])

    def test_pointers_and_prefix(self):
        result = self.compare()
        self.assertEqual(result['issues'], [])
        self.assertEqual(result['result'], 'STRONGLY_SUPPORTED_MEMBER')
        self.assertEqual(result['placements']['3'], [8, 16])
        self.assertEqual(result['fixups_equal'], 6)
        self.assertEqual(result['private_far_evidence'][0]['zero_prefix'], 2)
        self.assertEqual(result['contributions'][2]['initialized_ranges'], [[2, 8]])

    def test_reject_contradictions(self):
        for name, change in [
            ('offset', lambda: self.raw.__setitem__(0, 15)),
            ('alignment', lambda: self.raw.__setitem__(slice(0, 4), bytes.fromhex('1100 1300'))),
            ('wrap', lambda: self.raw.__setitem__(slice(0, 4), bytes.fromhex('feff 0000'))),
            ('selector', lambda: self.pool[0]['target'].update(segment=9)),
            ('missing', lambda: self.code.clear()),
            ('additive', lambda: self.pool[0].update(additive=True)),
            ('duplicate', lambda: self.code.append(selector(4))),
            ('relocated offset', lambda: self.code.append(selector(1))),
            ('unplaced pool', lambda: self.module['fixups'].pop(3)),
            ('frame', lambda: self.module['fixups'][1].update(frame_method=4)),
            ('one offset', lambda: self.module['fixups'].pop(0)),
            ('public', lambda: self.sym['segments'][7]['symbols'].append(dict(name='_x', offset=17))),
            ('hole', lambda: self.raw.__setitem__(7*64+16, 1)),
            ('pointer', lambda: self.raw.__setitem__(7*64+18, 9)),
            ('literal', lambda: self.raw.__setitem__(7*64+23, 1)),
            ('extra relocation', lambda: self.far.append(selector(16))),
            ('wrong group', lambda: self.module['groups'][0]['segments'].remove(4)),
            ('overlay', lambda: self.module['segments'][2].update(overlay='other')),
        ]:
            with self.subTest(case=name):
                change()
                self.assertEqual(self.compare()['result'], 'NO_COMPLETE_MATCH')
            self.setUp()

    def test_ownership_including_zero_prefix_and_chains(self):
        candidate = (1, self.compare()['private_far_evidence'], [])
        for pos in (16, 20, 23):
            other = (2, [], [dict(original_segment=8, original_offset=pos, initialized_ranges=[[0, 1]])])
            with self.assertRaisesRegex(FormatError, 'overlap'):
                check_owners([other, candidate], {})
            with self.assertRaisesRegex(FormatError, 'zero-fill'):
                check_owners([candidate], {(8, pos): 2})
        check_owners([candidate], {(8, 24): 2})
