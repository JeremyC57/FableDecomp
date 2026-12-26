import os, struct, sys, tempfile, unittest
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clone_size as c

CODE = {1: b'\x56\x68' + struct.pack('<I', 0x120) + b'\x8b\xf1' + b'\x90' * 16,        # push esi; push 120h
        2: b'\x56\x57\x68' + struct.pack('<I', 0xAC) + b'\x90' * 17,
        3: b'\xc3' + b'\xcc' * 23}


class T(unittest.TestCase):
    def run_judge(self, tables, hdr):
        w = {t + 44: k for t, k in tables.values()}
        return c.judge({n: t for n, (t, k) in tables.items()}, w.get, CODE.get, hdr)

    def test_difference_and_agreement(self):
        t = {'CCreatureAction_A': (100, 1), 'CCreatureAction_B': (200, 2)}
        bad, none, n = self.run_judge(t, {'CCreatureAction_A': {0x114}, 'CCreatureAction_B': {0xAC}})
        self.assertEqual((bad, none, n), ([('CCreatureAction_A', 1, 0x120, [0x114])], [], 2))

    def test_two_sizes_in_one_header_are_a_difference(self):
        bad, _, _ = self.run_judge({'CCreatureAction_A': (100, 1)}, {'CCreatureAction_A': {0x114, 0x120}})
        self.assertEqual(len(bad), 1)

    def test_inherited_clone_and_no_constant_are_not_judged(self):
        t = {'CCreatureAction_A': (100, 1), 'CCreatureAction_B': (200, 1), 'CCreatureAction_C': (300, 3)}
        self.assertEqual(self.run_judge(t, {k: {1} for k in t}), ([], [], 0))

    def test_missing_line_is_listed(self):
        self.assertEqual(self.run_judge({'CCreatureAction_A': (100, 1)}, {'CCreatureAction_A': set()}), ([], [('CCreatureAction_A', 0x120)], 0))

    def test_headers(self):
        with tempfile.TemporaryDirectory() as d:
            open(os.path.join(d, 'a.h'), 'w').write('class CCreatureAction_X;\nclass CCreatureAction_A : public B {\n};\n'
                'FABLE_STATIC_ASSERT_AT(3, sizeof(CCreatureAction_A) == 0x114);\n')
            self.assertEqual(c.headers([d]), {'CCreatureAction_A': {0x114}})


if __name__ == '__main__':
    unittest.main()
