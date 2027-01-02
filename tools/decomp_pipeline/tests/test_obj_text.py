#!/usr/bin/env python3
"""test_obj_text.py: which function of an object verify_and_land.obj_text grades. `objdump -d` is replaced by a written listing; no object, no compiler."""
import contextlib, io, os, subprocess, sys, types, unittest
from unittest import mock
D = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path[:0] = [D, os.path.dirname(D)]
import verify_and_land as V
def listing(*fns): return "".join("Disassembly of section .text:\n\n00000000 <%s>:\n   0:\t%s\tnop\n\n" % (n, "90 " * k) for n, k in fns)
def pick(leaf, *fns):
    with mock.patch.object(subprocess, "run", return_value=types.SimpleNamespace(stdout=listing(*fns))), contextlib.redirect_stderr(io.StringIO()) as e:
        b, sec, sym = V.obj_text("x.obj", leaf)
    return sym, len(b), sec, "WARN" in e.getvalue()
E = [("_$E1", 5), ("_$E2", 3), ("_$E20", 3), ("_$E22", 5), ("?Big@@YAXXZ", 7)]
class T(unittest.TestCase):
    def test_exact_name_before_a_longer_one(self): self.assertEqual(pick("_$E2", *E), ("_$E2", 3, 1, False))
    def test_exact_name_standing_last(self): self.assertEqual(pick("_$E2", *reversed(E)), ("_$E2", 3, 3, False))
    def test_part_of_a_name_takes_the_largest(self): self.assertEqual(pick("?Get@C", ("?Get@C@@QAEHXZ", 3), ("?Get@C@@QAEHH@Z", 6), ("?Big@@YAXXZ", 7))[:2], ("?Get@C@@QAEHH@Z", 6))
    def test_hash_of_an_unnamed_namespace(self): self.assertEqual(pick("?f@?A0x11111111@@YAXXZ", ("?f@?A0x22222222@@YAXXZ", 3), ("??$g@$1?f@?A0x22222222@@YAXXZ@@YAXXZ", 6))[:2], ("?f@?A0x22222222@@YAXXZ", 3))
    def test_no_leaf_takes_the_largest_and_is_silent(self): self.assertEqual(pick("", *E), ("?Big@@YAXXZ", 7, 4, False))
    def test_unknown_name_takes_the_largest_and_says_so(self): self.assertEqual(pick("_$E9", *E), ("?Big@@YAXXZ", 7, 4, True))
if __name__ == "__main__": unittest.main()
