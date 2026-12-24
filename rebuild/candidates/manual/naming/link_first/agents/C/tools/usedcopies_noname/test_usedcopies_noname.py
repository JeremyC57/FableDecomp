#!/usr/bin/env python3
"""usedcopies.py, the NONAME line: a used copy with equal bytes that calls a name without a home. No compiler, no Fable.exe: objects and image are made up here.
Run: python3 test_usedcopies_noname.py [FILE] (FILE = another version of usedcopies.py)"""
import collections, contextlib, io, os, re, struct, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); FILE = sys.argv.pop(1) if len(sys.argv) > 1 and sys.argv[1].endswith('.py') else os.path.join(HERE, 'usedcopies.py')
SRC = open(FILE).read(); assert SRC.rstrip().endswith('\nmain()'); SRC = SRC.rstrip()[:-len('main()')].replace('from neqx import *', '')
G, P, X, OWN = '??_GCPtr@@UAEPAXI@Z', '??1CPtr@@UAE@XZ', '??1CBase@@UAE@XZ', '??0CRow@@QAE@XZ'
HOME, BASE, ROW = 0x401000, 0x402000, 0x403000
def call(at, to): return b'\xe8' + struct.pack('<i', to - (at + 5))
class T(unittest.TestCase):
    def run_it(self, callee, image=None, used=True, defined=False, homes=(), tail=b'\xc3', selfs=(), leafs=()):
        t = collections.defaultdict(set, {G: {'%08x' % HOME}, X: {'%08x' % BASE}}); t.update({n: {'%08x' % a} for n, a in homes})
        img = image or call(HOME, BASE) + b'\xc3'
        S = {1: ('.text', bytearray(b'\xe8\0\0\0\0' + tail), [(1, callee, 20)]), 2: ('.text', bytearray(b'\xc3'), []), 3: ('.rdata', bytearray(4), [(0, '??_E' + G[4:], 6)] if used else [])}
        Y = [(G, 0, 1, 2), (OWN, 0, 2, 2), ('??_7CPtr@@6B@', 0, 3, 2)] + ([(callee, 0, 2, 2)] if defined else [])
        g = dict(collections=collections, re=re, struct=struct, sys=sys, os=type('O', (), {'path': type('P', (), {'exists': staticmethod(lambda p: True), 'isfile': staticmethod(lambda p: False)})}),
                 bind=lambda: (t, None), selfs=lambda: {'%08x' % ROW: OWN, **{'%08x' % a: n for n, a in selfs}}, read=lambda o: (S, Y), rd=lambda va, n: None if va > 0x1000000 else img[va - HOME:va - HOME + n], dw=lambda va: 0)
        exec(compile(SRC, FILE, 'exec'), g); g['leafname'] = lambda a: {'%08x' % x: n for n, x in leafs}.get(a, ''); old, sys.argv = sys.argv, ['x', 'dir', '%08x' % ROW]; out = io.StringIO()
        try:
            with contextlib.redirect_stdout(out), self.assertRaises(SystemExit) as e: g['main']()
        finally: sys.argv = old
        return int(e.exception.code), [l.split('\t') for l in out.getvalue().splitlines()]
    def test_name_without_home_is_told(self):
        rc, l = self.run_it(P); self.assertEqual(rc, 0); self.assertEqual(l, [['%08x' % ROW, 'NONAME', '%08x' % HOME, 'CALL ' + P, 'Fable.exe calls %08x %s' % (BASE, X), 'not defined here', G]])
    def test_defined_in_the_object(self): self.assertEqual(self.run_it(P, defined=True)[1][0][5], 'defined here')
    def test_right_name_says_nothing(self): self.assertEqual(self.run_it(X), (0, []))
    def test_unused_copy_says_nothing(self): self.assertEqual(self.run_it(P, used=False), (0, []))
    def test_wrong_home_is_a_difference_as_before(self):
        rc, l = self.run_it(P, homes=[(P, 0x409000)]); self.assertEqual((rc, l[0][1], len(l)), (1, '%08x' % HOME, 1)); self.assertIn('DIFF CALL ' + P, l[0][5])
    def test_other_bytes_are_a_difference_as_before(self):
        rc, l = self.run_it(P, tail=b'\x90'); self.assertEqual((rc, len(l)), (1, 1)); self.assertIn('DIFF at 5', l[0][5])
    def test_home_outside_the_image(self):   # stopped with a TypeError before
        rc, l = self.run_it(X, homes=[(G, 0x13333b4)]); self.assertEqual((rc, l[0][5]), (1, 'DIFF home is outside the image'))
    def test_other_hash_of_an_anonymous_namespace(self):
        n = '?Best@?A0x%s@@YIXXZ'; self.assertEqual(self.run_it(n % '67ff33d3', homes=[(n % 'bf588e90', BASE)]), (0, []))
        self.assertEqual(self.run_it(n % '67ff33d3', homes=[(n.replace('Best', 'Worst') % 'bf588e90', BASE)])[1][0][1], 'NONAME')
    def test_the_rows_own_name_is_printed(self):
        l = self.run_it(P, homes=[('?Dtor@T@@QAEXXZ', BASE)], selfs=[('??1CTrue@@UAE@XZ', BASE)])[1]; self.assertEqual(l[0][4], 'Fable.exe calls %08x ??1CTrue@@UAE@XZ' % BASE)
    def test_name_of_the_landed_source(self):   # the callee's row has no name in self_symbols.tsv; a caller bound an old name to it
        self.assertEqual(self.run_it(P, homes=[('?Dtor@T@@QAEXXZ', BASE)], leafs=[(P, BASE)]), (0, []))
        l = self.run_it(P, leafs=[('??1COther@@UAE@XZ', BASE)])[1]; self.assertEqual(l[0][4], 'Fable.exe calls %08x ??1COther@@UAE@XZ' % BASE)
    def test_self_symbols_goes_before_the_source(self):
        l = self.run_it(P, selfs=[('??1CTrue@@UAE@XZ', BASE)], leafs=[(P, BASE)])[1]; self.assertEqual(l[0][4], 'Fable.exe calls %08x ??1CTrue@@UAE@XZ' % BASE)
    def test_leaf_line_is_read(self):
        g = dict(os=os, re=re); exec(compile(SRC, FILE, 'exec'), g)
        with tempfile.TemporaryDirectory() as d:
            q = os.path.join(d, 'rebuild/src/compiled/00/54'); os.makedirs(q); open(q + '/CEditBox_dtor_005408f0.cpp', 'w').write('// a\n// Leaf: ' + P + '\nint x;\n'); open(q + '/Other_005408f1.cpp', 'w').write('int x;\n')
            old = os.environ.get('W'); os.environ['W'] = d
            try: self.assertEqual([g['leafname'](a) for a in ('005408f0', '005408f1', '005408f2')], [P, '', ''])
            finally: os.environ.pop('W') if old is None else os.environ.__setitem__('W', old)
if __name__ == '__main__': unittest.main()
