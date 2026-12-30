#!/usr/bin/env python3
"""test_order_link.py: order_link.solve. Run: python3 test_order_link.py"""
import os, sys, unittest
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import order_link as O
A = list('abcdef')
class T(unittest.TestCase):
    def test_nothing_to_do(self): self.assertEqual(O.solve(A, [('a', 'c')], ['b', 'e'], set())[0], A)
    def test_home_later(self):
        out = O.solve(A, [], [], set(), [('e', 'b')])[0]; self.assertLess(out.index('e'), out.index('b')); self.assertEqual(sorted(out), A); self.assertEqual(O.wrong(out, [('e', 'b')]), [])
    def test_startup_order_is_kept(self):
        out = O.solve(A, [('e', 'b')], ['b', 'c', 'd'], set())[0]; self.assertEqual(O.wrong(out, [('e', 'b'), ('b', 'c'), ('c', 'd')]), [])
    def test_ring(self):
        out, m = O.solve(A, [('e', 'b')], ['b', 'e'], set()); self.assertIsNone(out); self.assertIn('ring', m[0]); self.assertIn('b', m[0]); self.assertIn('e', m[0])
    def test_known_ring_left_out(self): self.assertEqual(O.solve(A, [('e', 'b')], ['b', 'e'], {('e', 'b')})[0], A)
    def test_missing(self): self.assertEqual(O.solve(A, [('x', 'b')], [], set()), (None, ['no line in link_order.txt: x']))
    def test_thin_row(self):
        src = {'x': '#include "../00/00/A_0000000b.cpp"\n', '0000000b': '#include "A_0000000c.cpp"\n', 'y': '// #include "A_0000000c.cpp"\n', 'z': '#include "A_0000000z.h"\n'}
        o = lambda a: O.owner(a, {'0000000c'}, lambda r: src.get(r, '')); self.assertEqual([o(a) for a in ('0000000c', 'x', 'y', 'z', 'none')], ['0000000c', '0000000c', '', '', ''])
    def test_thin_row_with_a_line_left_behind(self):
        src = {'x': '#include "A_0000000c.cpp"\n', '0000000c': 'int c;\n', 'r1': '#include "A_0000000d.cpp"\n', '0000000d': '#include "A_0000000d.cpp"\n'}; o = lambda a, have: O.owner(a, have, lambda r: src.get(r, ''))
        self.assertEqual(o('x', {'x', '0000000c'}), '0000000c'); self.assertEqual(o('x', {'x'}), ''); self.assertEqual(o('r1', {'r1', '0000000d'}), ''); self.assertEqual(o('0000000c', {'0000000c'}), '0000000c')
    def test_one_include(self):
        i = '#include "A_0000000c.cpp"'; self.assertEqual(O.one_include('// a\n/* b\n c */\n' + i + '   // the parent\n'), i + '   // the parent')
        self.assertEqual([O.one_include(t) for t in (i + '\nint more;\n', 'int a;\n' + i, '', '// ' + i, i + '\n' + i)], [''] * 5)
    def test_thin_lines_out(self):
        src = lambda r: '#include "A_0000000c.cpp"' if r in ('x', 'y') else ''; c = '0000000c'
        objs, F, start, rings, n, sp = O.thin(['x', 'a', c, 'b', 'y'], [['a', 'x', 'f', 'same'], ['a', c, 'f', 'same'], ['a', 'y', 'g', 'same'], ['x', 'y', 'f', 'same'], ['b', 'a', 'h', 'z']], ['a', 'x', 'y', 'b'], {('b', 'a')}, src)
        self.assertEqual((objs, n, start, rings, sp), (['a', c, 'b'], 2, ['a', c, 'b'], {('b', 'a')}, {})); self.assertEqual(F, [['a', c, 'f', 'same'], ['a', c, 'g', 'same'], ['b', 'a', 'h', 'z']])
        self.assertEqual(O.thin(['a', 'x', c], [], [], {('x', 'a')}, src)[3], {(c, 'a')})
    def test_thin_nothing_to_do(self): self.assertEqual(O.thin(A, [['a', 'b', 'f']], ['a'], set(), lambda r: ''), (A, [['a', 'b', 'f']], ['a'], set(), 0, {}))
    def test_split_start_up(self):
        self.assertEqual(O.splits(['a', 'b', 'b', 'c']), {}); self.assertEqual(O.splits(['a', 'b', 'a', 'a', 'c', 'd', 'c']), {'a': 1, 'c': 1})
        self.assertEqual(O.thin(['x', 'a', '0000000c', 'y'], [], ['x', 'a', 'y'], set(), lambda r: '#include "A_0000000c.cpp"' if r in ('x', 'y') else '')[5], {'0000000c': 1})
    def test_main_stops_on_a_split(self):
        import contextlib, io, tempfile
        here = os.getcwd()
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(d + '/rebuild/oracles'); w = lambda f, t: open(d + '/rebuild/oracles/link_order' + f, 'w').write(t)
            for a, t in (('00000001', '#include "A_00000003.cpp"\n'), ('00000004', '#include "A_00000003.cpp"\n'), ('00000002', 'int a;\n'), ('00000003', 'int b;\n')): os.makedirs(d + '/rebuild/src/compiled/00/00', exist_ok=True); open(d + '/rebuild/src/compiled/00/00/A_%s.cpp' % a, 'w').write(t)
            w('.txt', '00000001\n00000002\n00000003\n00000004\n'); w('_first.tsv', 'h\tc\tf\n'); w('_startup.txt', '00000001\n00000002\n00000004\n'); w('_rings.tsv', 'a\tb\n')
            os.chdir(d); r = lambda f: open(d + '/rebuild/oracles/link_order' + f).read().split()
            try:
                with contextlib.redirect_stdout(io.StringIO()) as out: a = O.main(['--thin', '--write']); k = r('.txt'); b = O.main(['--thin', '--write', '--split=0x00000003'])
            finally: os.chdir(here)
            self.assertEqual((a, k, b), (1, ['00000001', '00000002', '00000003', '00000004'], 0)); self.assertIn('00000003', out.getvalue()); self.assertEqual(r('.txt'), ['00000003', '00000002']); self.assertEqual(r('_startup.txt'), ['00000003', '00000002'])
    def test_wrong(self): self.assertEqual(O.wrong(A, [('e', 'b'), ('a', 'b')]), [('e', 'b')])
if __name__ == '__main__': unittest.main()
