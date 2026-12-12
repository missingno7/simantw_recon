import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import tu_assembly as tu


class TuAssemblyParsingTests(unittest.TestCase):
    def test_intake_never_overwrites_an_earlier_review(self):
        import tempfile
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as tmp, patch.object(tu, 'UNITS', Path(tmp)):
            source = Path(tmp) / 'new.c'
            source.write_text('int f(void) { return 1; }')
            name, original = tu.reviewed_folder('trial', source, True)
            self.assertEqual(name, 'trial')
            (original / 'unit.c').write_text('prior')
            key, fresh = tu.reviewed_folder('trial', source, True)
            self.assertEqual(key, 'trial_' + tu.identity(source)['sha256'][:10])
            self.assertNotEqual(original, fresh)
            with self.assertRaises(FileExistsError):
                tu.reviewed_folder('trial', source, True)
            self.assertEqual(tu.reviewed_folder('trial', source, False), (name, original))
            self.assertEqual((original / 'unit.c').read_text(), 'prior')

    def test_reviewed_pascal_public_requires_unique_external_definition(self):
        src = 'long far pascal _export IndirectDlgProc(unsigned msg) { return 0; }'
        check = tu.reviewed_pascal_definition
        self.assertTrue(check(src, 'INDIRECTDLGPROC'))
        for symbol in ('_INDIRECTDLGPROC', 'IndirectDlgProc', 'OTHER'):
            self.assertFalse(check(src, symbol))
        for bad in (src.replace('pascal', 'cdecl'), src.replace('pascal', '/* pascal */'),
                    'static ' + src, src.split('{')[0] + ';',
                    src + '\n' + src.replace('IndirectDlgProc', 'IndirectDlgPROC')):
            with self.subTest(source=bad):
                self.assertFalse(check(bad, 'INDIRECTDLGPROC'))

    def test_split_items_keeps_member_definition_text_and_names(self):
        source = 'extern int far State;\nstatic char label[] = "x";\nvoid far A(void) { State++; }'
        items = tu.split_items(source)
        self.assertEqual([item["kind"] for item in items], ["declaration", "declaration", "definition"])
        self.assertEqual(items[-1]["name"], "A")
        self.assertIn("State++", items[-1]["text"])

    def test_declaration_order_constraint_moves_only_named_declaration(self):
        declarations = [
            {"names": ["_Later"], "text": "extern int _Later;"},
            {"names": ["_Earlier"], "text": "extern int _Earlier;"},
        ]
        ordered = tu.apply_declaration_order(declarations, [{"before": "_Earlier", "after": "_Later"}])
        self.assertEqual([item["names"][0] for item in ordered], ["_Earlier", "_Later"])

    def test_split_items_accepts_only_pool_scaffold_alloc_text_pragma(self):
        items = tu.split_items('#pragma alloc_text(RUN2_TEXT, A, B)\nvoid A(void) { }')
        self.assertEqual(items[0]["text"], "#pragma alloc_text(RUN2_TEXT, A, B)")
        with self.assertRaises(tu.FormatError):
            tu.split_items('#pragma optimize("e")\nvoid A(void) { }')


if __name__ == "__main__":
    unittest.main()
