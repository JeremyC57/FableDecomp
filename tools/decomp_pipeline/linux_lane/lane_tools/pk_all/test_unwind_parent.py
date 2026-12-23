#!/usr/bin/env python3
"""test_unwind_parent.py: the self line of an EH unwind row gives its name the parent's address (pk_all.unwind_parents, source c). No game file is read."""
import os, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = tempfile.mkdtemp(); os.environ['FABLE_ROOT'] = ROOT; sys.path[:0] = [HERE, os.path.normpath(os.path.join(HERE, '../../..'))]; sys.argv = sys.argv[:1]
import pk_all as P
FUN = '// EH unwind funclet @ 0x%s of A::A (parent @ 0x%s): funclet block offset 0x0)\n#include "../src/compiled/00/c0/A_A_%s.cpp"\n'

def put(p, t):
    p = os.path.join(ROOT, 'rebuild', p); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w').write(t)
def tables(self_, bind=()):
    put('oracles/self_symbols.tsv', 'address\tsymbol\tstatus\tname\n' + ''.join('%s\t%s\tMATCH\t-\n' % x for x in self_))
    put('oracles/reloc_bindings.tsv', 'symbol\ttarget\n' + ''.join('%s\t%s\n' % x for x in bind)); put('oracles/auto-re-candidates.tsv', 'address\tname\tlength\n')
    P._TAB = None; b, c, _ = P.tables(); return b, c

class T(unittest.TestCase):
    def setUp(self):
        P.ROOT = ROOT
        put('src/compiled/01/21/global_Unwind_01210d80.cpp', FUN % ('01210D80', '00C0A610', '00c0a610'))
        put('src/compiled/01/21/global_Unwind_01210d90.cpp', '// no unwind row: it only shares a unit\n#include "../src/compiled/00/c0/A_A_00c0a610.cpp"\n')
        put('src/compiled/01/22/global_StaticInit_01224010.cpp', '// a static initialiser, funclet block offset is not stated in an include row\nvoid f() { }\n')
        put('src/compiled/00/c0/A_A_00c0a610.cpp', '// Leaf: ??0A@@QAE@XZ\n')
    def test_only_the_unwind_row_has_a_line(self): self.assertEqual(tables([('01210d80', '??0A@@QAE@XZ')])[1]['??0A@@QAE@XZ'], {0xc0a610})
    def test_the_parent_has_a_line_too(self): self.assertEqual(tables([('00c0a610', '??0A@@QAE@XZ'), ('01210d80', '??0A@@QAE@XZ')])[1]['??0A@@QAE@XZ'], {0xc0a610})
    def test_other_rows_keep_their_own_address(self):
        c = tables([('01210d90', 'thin'), ('01224010', 'init'), ('01215550', 'no_source'), ('00c0a610', 'low')])[1]
        self.assertEqual([c[k] for k in ('thin', 'init', 'no_source', 'low')], [{0x1210d90}, {0x1224010}, {0x1215550}, {0xc0a610}])
    def test_an_outdated_name_keeps_the_funclet_address(self):   # the parent was renamed since: the old name must not get the parent's address
        c = tables([('00c0a610', 'new'), ('01210d80', 'old')])[1]; self.assertEqual((c['new'], c['old']), ({0xc0a610}, {0x1210d80}))
    def test_bindings_are_not_touched(self): self.assertEqual(tables([], [('u', '0x01210d80')])[0]['u'], {0x1210d80})
    def test_a_wrong_parent_copy_still_counts(self):      # the name keeps an address, so a copy that differs from the parent is still compared
        self.assertTrue(tables([('01210d80', 'x')])[1]['x'])
    def test_leaf_index(self):   # rows without a self_symbols line count with their own Leaf line
        L = lambda a, n, x='': put('src/compiled/00/55/x_%s.cpp' % a, '%s// Leaf: %s\n' % (x, n))
        L('00550010', '?one@@YAXXZ'); L('00550020', '?two@@YAXXZ'); L('00550030', '?two@@YAXXZ'); L('00550040', 'short'); L('00550050', '?has@@YAXXZ'); L('00550060', '?bound@@YAXXZ'); L('00550070', '?f@?A0x12345678@@YAXXZ')
        L('00550080', '?fun@@YAXXZ', '// funclet block offset 0x0\n')
        c = tables([('00550050', '?table@@YAXXZ')], [('?bound@@YAXXZ', '0x00550099')])[1]
        self.assertEqual({k: v for k, v in c.items() if k != '??0A@@QAE@XZ'}, {'?one@@YAXXZ': {0x550010}, '?table@@YAXXZ': {0x550050}})
    def test_leaf_index_file(self):
        k = os.path.join(ROOT, 'index.tsv'); os.environ['PK_LEAF_INDEX'] = k
        try:
            a = P.leaf_index({}); self.assertTrue(os.path.exists(k)); self.assertEqual(P.leaf_index({'anything': 1}), a)
        finally: del os.environ['PK_LEAF_INDEX']

if __name__ == '__main__': unittest.main()
