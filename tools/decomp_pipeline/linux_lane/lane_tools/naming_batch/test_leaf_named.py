#!/usr/bin/env python3
"""respell_batch.leaf_named: pk_all's `# leaf` line must name the leaf that was asked for."""
import os, sys, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.dont_write_bytecode = True
os.chdir(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(LT)))))
import respell_batch as RB   # noqa: E402
A = '?AddMorph@?A0x%s@@YIXABVCSkeletalMorphs@@@Z'
class T(unittest.TestCase):
    def test_same(self): self.assertTrue(RB.leaf_named('# leaf ?f@@YAXXZ  source_a=yes  \nEQ\t1', '?f@@YAXXZ'))
    def test_substring(self): self.assertTrue(RB.leaf_named('# leaf ??1CFoo@@QAE@XZ  source_a=yes  ', '??1CFoo'))
    def test_anon(self): self.assertTrue(RB.leaf_named('# leaf %s  source_a=yes  ' % (A % '9cb52f1b'), A % '47732b4d'))
    def test_no_leaf_given(self): self.assertTrue(RB.leaf_named('# leaf None  source_a=no  ', ''))
    def test_other_function(self): self.assertFalse(RB.leaf_named('# leaf ?_M_insert_overflow@@QAEXXZ  source_a=yes  ', A % '47732b4d'))
    def test_none(self): self.assertFalse(RB.leaf_named('# leaf None  source_a=no  no leaf', '?f@@YAXXZ'))
    def test_empty(self): self.assertFalse(RB.leaf_named('', '?f@@YAXXZ'))
if __name__ == '__main__': unittest.main()
