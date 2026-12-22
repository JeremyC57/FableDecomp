#!/usr/bin/env python3
"""respell_batch.kit_sources: the kit's own changed sources that a row's text includes. The HEAD object of an EH funclet or Option S row needs HEAD's
text of them, else the respelt text is compared with itself (first case 0x012167D0 under 0x00C74360). No compiler. Run: python3 test_kit_sources.py [-v]"""
import os, sys, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); sys.dont_write_bytecode = True
import respell_batch as RB   # noqa: E402
P = 'rebuild/src/compiled/00/c7/'; A, B, C = P + 'parent.cpp', P + 'middle.cpp', P + 'other.cpp'
inc = lambda p: b'#include "../src/compiled/' + p[len('rebuild/src/compiled/'):].encode() + b'"\n'
class T(unittest.TestCase):
    def setUp(self): self.old, RB.head_bytes = RB.head_bytes, lambda p: self.head.get(p); self.head, self.work = {}, {}
    def tearDown(self): RB.head_bytes = self.old
    def ks(self, texts, changed): return RB.kit_sources(texts, changed, lambda p: self.work.get(p, b''))
    def test_direct(self): self.assertEqual(self.ks([b'// EH unwind funclet\n' + inc(A)], [A, C]), [A])
    def test_unchanged_parent(self): self.assertEqual(self.ks([inc(A)], [C]), [])
    def test_through_another(self): self.work[B] = inc(A); self.assertEqual(self.ks([inc(B)], [A]), [A])
    def test_through_head_only(self): self.head[B] = inc(A); self.assertEqual(self.ks([inc(B)], [A]), [A])
    def test_head_text_only(self): self.assertEqual(self.ks([inc(A), b'int x;\n'], [A]), [A])
    def test_header_is_no_source(self): self.assertEqual(self.ks([b'#include "engine/CMovie.h"\n'], ['rebuild/include/engine/CMovie.h']), [])
    def test_comment_is_no_include(self): self.assertEqual(self.ks([b'// ' + inc(A)], [A]), [])
    def test_ring(self): self.work[A], self.work[B] = inc(B), inc(A); self.assertEqual(self.ks([inc(A)], [A, B]), sorted([A, B]))
if __name__ == '__main__': unittest.main()
