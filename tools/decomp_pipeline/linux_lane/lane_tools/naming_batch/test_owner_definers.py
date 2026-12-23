#!/usr/bin/env python3
"""respell_batch.owner_definers: which landed rows outside the kit are linked beside it as definers of a new own name (C_ATEXIT_1, 2026-12-23).
  in    a row with the same external name, also for a name that only looks like a compiler static; out   rows of the kit, other names, `_$E<n>`.
No compiler. Run: python3 test_owner_definers.py [-v]"""
import os, sys, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); sys.dont_write_bytecode = True
os.chdir(os.path.abspath(os.path.join(HERE, *['..'] * 5)))
import respell_batch as RB   # noqa: E402
L = ['00401000\t?F@@YIXXZ\tMATCH', '00402000\t?F@@YIXXZ\tMATCH', '00403000\t_$E1\tMATCH', '00404000\t_$E12\tMATCH', '00405000\t?_$E1@@YAXXZ\tMATCH', '00406000\t__E1\tMATCH', 'x']
class T(unittest.TestCase):
    def go(self, ok, selfs): return RB.owner_definers(L, ok, selfs)
    def test_external_name_stays(self): self.assertEqual(self.go({'00401000'}, ['?F@@YIXXZ']), {'00402000'})
    def test_exit_static_is_left_out(self): self.assertEqual(self.go({'00407000'}, ['_$E1', '_$E12']), set())
    def test_both_in_one_kit(self): self.assertEqual(self.go({'00407000'}, ['_$E1', '?F@@YIXXZ']), {'00401000', '00402000'})
    def test_lookalikes_are_external(self): self.assertEqual(self.go(set(), ['?_$E1@@YAXXZ', '__E1']), {'00405000', '00406000'})
    def test_other_name(self): self.assertEqual(self.go(set(), ['?G@@YIXXZ']), set())
if __name__ == '__main__': unittest.main()
