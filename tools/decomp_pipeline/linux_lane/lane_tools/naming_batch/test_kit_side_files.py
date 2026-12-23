#!/usr/bin/env python3
"""respell_batch: what build() reads beside the KIT.tsv, and the leaf of a funclet row without a self line.
  kit_flags    CATALOG_EDITS.tsv gives HEAD's flags of the rows whose CompilerFlags the kit changes ('-' is no flags)
  kit_offsets  OFFSETS.tsv gives the sixth LEAFEQ column, for exactly the pair it names
  head_leaf    a row's self, else the `// Leaf:` line of the new source taken back to HEAD's name (first case 0x01216AD0, a funclet of 0x00CA6A30)
  leafeq_plan  the pair marked fs is the self of the proof, never a callee
No compiler. Run: python3 test_kit_side_files.py [-v]"""
import os, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.dont_write_bytecode = True
os.chdir(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(LT)))))
import respell_batch as RB   # noqa: E402
ROW = '01216ad0'; OLD, NEW = '?GetOrCreate@COld@@QAEHXZ', '?GetPin@CNew@@UAEHXZ'; OLDC, NEWC = '??1COldLock@@QAE@XZ', '??1CNewLock@@QAE@XZ'
REAL = '__real@3f800000', '__real@40000000'
def beside(**files):
    d = tempfile.mkdtemp()
    for n, t in files.items(): open(os.path.join(d, n + '.tsv'), 'w').write(t)
    return os.path.join(d, 'KIT.tsv')
class T(unittest.TestCase):
    def test_no_files(self):
        k = beside(); self.assertEqual((RB.kit_flags(k), RB.kit_offsets(k)), ({}, {}))
    def test_flags(self):
        k = beside(CATALOG_EDITS='address\tfield\told\tnew\n004e711e\tCompilerFlags\t/O2 /Oy /W3 /O1 /Oy-\t/O2 /Oy /W3\n004e711e\tModule\tA\tB\n00ca48c0\tCompilerFlags\t-\t/O2 /Oy /W3 /EHsc\n')
        f = RB.kit_flags(k); self.assertEqual(f, {'004e711e': '/O2 /Oy /W3 /O1 /Oy-', '00ca48c0': ''})
        self.assertEqual([RB.flags_of(dict(CompilerFlags=f[a])) for a in ('004e711e', '00ca48c0')], [['/O1', '/Oy-'], []])
    def test_offsets(self):
        o = RB.kit_offsets(beside(OFFSETS='%s\t%s\t%s\t1a\n' % ((ROW,) + REAL)))
        self.assertEqual(o.get((ROW,) + REAL), ('1a',)); self.assertEqual(len(o), 1)
        self.assertIsNone(o.get((ROW, REAL[0], REAL[0]))); self.assertIsNone(o.get(('01216ad8',) + REAL))
    def test_head_leaf(self):
        src = '// a funclet\n// Leaf: %s\n// Flags: /EHsc\n' % NEW; mp = [(OLDC, NEWC, {}), (OLD, NEW, {})]
        self.assertEqual(RB.head_leaf(ROW, {}, src, mp), OLD)                          # no self line: the new name goes back to HEAD's
        self.assertEqual(RB.head_leaf(ROW, {}, src, mp[:1]), NEW)                      # the parent keeps its name
        self.assertEqual(RB.head_leaf(ROW, {ROW + '#self': 'S'}, src, mp), 'S')        # a self line wins
        self.assertEqual(RB.head_leaf(ROW, {}, '// no such line\n', mp), '')
    def test_plan(self):
        self_, calls = RB.leafeq_plan([(OLDC, NEWC, dict(self='n')), (OLD, NEW, dict(self='n', fs='y'))], OLD)
        self.assertEqual((self_, calls), ((OLD, NEW), [(OLDC, NEWC)]))
        self_, calls = RB.leafeq_plan([(OLDC, NEWC, dict(self='n')), (OLD, NEW, dict(self='n'))], OLD)   # without the mark there is no self pair
        self.assertIsNone(self_)
if __name__ == '__main__': unittest.main()
