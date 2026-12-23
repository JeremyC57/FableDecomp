#!/usr/bin/env python3
"""test_definer_units.py: respell_batch.definer_units, the OPTION_S.tsv lines of OWNER_DEFINERS.txt rows that compile a kit row's file.
No compiler. Run: python3 test_definer_units.py [-v]"""
import os, sys, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(LT, 'coordinator', 'kit'), os.path.join(LT, 'coordinator')]; sys.dont_write_bytecode = True
import respell_batch as RB   # noqa: E402
UNIT, THIN, FUN, OTHER = '00c32160', '00c322e0', '012141e0', '00401000'
INC = '#include "../src/compiled/%s/%s/Row_%s.cpp"\n'
def inc(a): return INC % (a[:2], a[2:4], a)
def lines(texts, ok): return RB.definer_units(set(texts), ok, texts.get)
class T(unittest.TestCase):
    def test_funclet_row_takes_its_direct_parent(self):
        self.assertEqual(lines({FUN: '// EH unwind funclet @ 0x012141E0\n' + inc(THIN)}, [UNIT, THIN]), {(FUN, THIN)})
    def test_no_include_is_refused(self):
        self.assertEqual(lines({FUN: '// Leaf: ?F@@YAXXZ\nvoid F() {}\n'}, [UNIT, THIN]), set())
    def test_include_in_a_comment_is_refused(self):
        self.assertEqual(lines({FUN: '// ' + inc(THIN) + 'void F() {}\n'}, [UNIT, THIN]), set())
    def test_include_of_a_row_outside_the_kit_is_refused(self):
        self.assertEqual(lines({FUN: inc(OTHER)}, [UNIT, THIN]), set())
    def test_code_beside_the_include_is_refused(self):
        self.assertEqual(lines({FUN: inc(THIN) + 'void F() {}\n'}, [UNIT, THIN]), set())
    def test_header_include_is_refused(self):
        self.assertEqual(lines({FUN: '#include "libpk/PKCTRArray.h"\n'}, [UNIT, THIN]), set())
    def test_no_source_is_refused(self):
        self.assertEqual(lines({FUN: ''}, [UNIT, THIN]), set())
if __name__ == '__main__': unittest.main()
