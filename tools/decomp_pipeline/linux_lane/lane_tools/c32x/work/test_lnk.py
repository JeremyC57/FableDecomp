#!/usr/bin/env python3
"""test_lnk.py: lnk.py links more objects than a Windows command line holds, and leaves no link.log when the link did not run to an end.
Environment as for lnk.py (FABLE_ROOT, FABLE_WINE, WINEPREFIX); about 20 s."""
import sys; sys.dont_write_bytecode = True
import os, subprocess, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); CC = os.path.join(os.path.dirname(HERE), 'fx', 'cc.py')

class T(unittest.TestCase):
    @classmethod
    def setUpClass(c):
        c.t = tempfile.TemporaryDirectory(); c.d = c.t.name
        for n, v in (('a', 1), ('b', 2)):
            src = f'{c.d}/{n}.cpp'; open(src, 'w').write('int fAAAA() { return %d; }\n' % v)
            subprocess.run([sys.executable, '-I', CC, src, f'{c.d}/{n}.obj', '/O2', '/Oy', '/W3'], check=True, capture_output=True, timeout=100)
        c.a, c.b = f'{c.d}/a.obj', f'{c.d}/b.obj'; o = open(c.a, 'rb').read(); assert b'fAAAA' in o
        c.many = []; long = f"{c.d}/{'x' * 60}"; os.mkdir(long)
        for i in range(520): p = f'{long}/o{i:04d}.obj'; open(p, 'wb').write(o.replace(b'fAAAA', b'f%04d' % i)); c.many.append(p)
    @classmethod
    def tearDownClass(c): c.t.cleanup()
    def link(self, n, objs, stale=False):
        out = f'{self.d}/{n}'
        if stale:
            os.mkdir(out)
            for f in ('link.log', 'lnk.dll'): open(f'{out}/{f}', 'w').write('old')
        r = subprocess.run([sys.executable, '-I', f'{HERE}/lnk.py', out] + objs, capture_output=True, text=True, timeout=200)
        log = f'{out}/link.log'; return r.returncode, open(log).read() if os.path.exists(log) else None
    def test_many(self):
        self.assertGreater(sum(len(p) + 3 for p in self.many), 32767)
        rc, log = self.link('many', self.many); self.assertEqual(rc, 0); self.assertNotIn('error', log)
    def test_many_dup(self):   # the clash behind 520 other objects is still seen
        rc, log = self.link('mdup', self.many + [self.a, self.b]); self.assertEqual(rc, 0); self.assertIn('LNK2005', log); self.assertIn('?fAAAA@@YAHXZ', log)
    def test_no_objects(self): self.assertEqual(self.link('none', [])[0], 0)   # definers alone, with no definer
    def test_failed(self):   # missing input, corrupt input: no log, also none of an earlier run
        bad = f'{self.d}/bad.obj'; open(bad, 'w').write('not COFF')
        for n, o in (('miss', f'{self.d}/nofile.obj'), ('corrupt', bad)): self.assertEqual(self.link(n, [self.a, o], stale=True), (1, None))

if __name__ == '__main__': unittest.main()
