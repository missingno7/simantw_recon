import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from common import FormatError
import lzss_package as pkg


class LzssPackageTest(unittest.TestCase):
    def setUp(self):
        names = [str(n) for n in range(14)]
        self.groups = [names[:5], names[5:11], names[11:]]
        self.rows = {n: dict(identity=dict(sha256=sorted(pkg.OLD)[i % 3])) for i, n in enumerate(names)}
        self.rows.update({n: dict(identity=dict(sha256=h)) for n, h in pkg.DONORS.items()})

    def test_partial_and_duplicate(self):
        pkg.check_scope(self.rows, self.groups)
        with self.assertRaises(FormatError):
            pkg.check_scope(self.rows, self.groups[:-1])
        self.groups[1][0] = self.groups[0][0]
        with self.assertRaises(FormatError):
            pkg.check_scope(self.rows, self.groups)

    def test_donor_drift(self):
        self.rows['_unpackHandle']['identity']['sha256'] = 'another object'
        with self.assertRaises(FormatError):
            pkg.check_scope(self.rows, self.groups)

    def test_bss_drift(self):
        pkg.check_reservations([(10, 0xCC28, 42, '_BSS')])
        for holes in ([], [(10, 0xCC28, 40, '_BSS')], [(10, 0xCC34, 42, '_BSS')]):
            with self.assertRaises(FormatError):
                pkg.check_reservations(holes)
