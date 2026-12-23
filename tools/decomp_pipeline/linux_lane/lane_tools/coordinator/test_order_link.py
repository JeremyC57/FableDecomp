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
    def test_wrong(self): self.assertEqual(O.wrong(A, [('e', 'b'), ('a', 'b')]), [('e', 'b')])
if __name__ == '__main__': unittest.main()
