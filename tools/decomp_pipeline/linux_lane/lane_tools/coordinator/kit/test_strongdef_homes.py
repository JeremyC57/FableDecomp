#!/usr/bin/env python3
"""strongdef_check: a selection change in a row that is not the symbol's home is read with the real home as the home (first case 0x00675E20 with the homes
0x00431020, 0x00431102 and 0x0043314A, kit C_ONE_06D). Runs the whole script on small object files written here, in a temporary folder: no compiler, no
Fable.exe. Every case but `test_debt`, `test_identical` and `test_landed_home` must still stop. Run: python3 test_strongdef_homes.py
(STRONGDEF_SCRIPT=path runs another version of the script)."""
import os, re, shutil, struct, subprocess, sys, tempfile, unittest
KD = os.path.dirname(os.path.abspath(__file__)); SCRIPT = os.environ.get('STRONGDEF_SCRIPT') or os.path.join(KD, 'strongdef_check.py')
SYM = '??$Transfer@J@CPersistContext@@QAEXAAJ@Z'; H, A, B = '00001000', '00002000', '00000800'
def obj(path, funcs):
    """funcs: (name, code, selection, referenced names); each one a COMDAT .text section of its own"""
    strt = b''; syms = []; idx = {}; names = [f[0] for f in funcs] + sorted({r for f in funcs for r in f[3]} - {f[0] for f in funcs})
    def s8(n):
        nonlocal strt
        strt += n.encode() + b'\0'; return struct.pack('<II', 0, 4 + len(strt) - len(n) - 1)
    recs = b''; n = 0
    for k, f in enumerate(funcs):
        recs += struct.pack('<8sIhHBB', b'.text', 0, k + 1, 0, 3, 1) + struct.pack('<IHHIHB3x', len(f[1]), len(f[3]), 0, 0, 0, f[2]); n += 2
    for x in names:
        d = [k for k, f in enumerate(funcs) if f[0] == x]; idx[x] = n
        recs += s8(x) + struct.pack('<IhHBB', 0, d[0] + 1 if d else 0, 0x20, 2, 0); n += 1
    off = 20 + 40 * len(funcs); heads = b''; body = b''
    for f in funcs:
        rel = b''.join(struct.pack('<IIH', 1 + 5 * k, idx[r], 20) for k, r in enumerate(f[3])); p = off + len(body)
        heads += struct.pack('<8sIIIIIIHHI', b'.text', 0, 0, len(f[1]), p, p + len(f[1]) if rel else 0, 0, len(f[3]), 0, 0x60501020); body += f[1] + rel
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'wb').write(struct.pack('<HHIIIHH', 0x14c, len(funcs), 0, off + len(body), n, 0, 0) + heads + body + recs + struct.pack('<I', 4 + len(strt)) + strt)
ANY, NODUP = 2, 1
HOME = b'\xe9' + b'\0' * 8 + b'\xc3'; COPY = b'\x90' + b'\0' * 6 + b'\xc3'
class T(unittest.TestCase):
    def run_kit(self, home=ANY, homehead=NODUP, copy=COPY, ref=False, t3=True, order=(B, H, A), hself=True, third=None, inkit=True):
        d = tempfile.mkdtemp(); self.addCleanup(shutil.rmtree, d)
        def w(p, t):
            p = os.path.join(d, p); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w').write(t)
        w('rebuild/build_candidates.ps1', ''.join("    [pscustomobject]@{\n        Address = '%s'\n        Source = 'f_%s.cpp'\n    }\n" % (a, a) for a in order))
        for a in order: w('rebuild/src/compiled/f_%s.cpp' % a, '// Leaf: ?Own_%s@@YAXXZ\nvoid Transfer();   // CPersistContext\n' % a)
        w('rebuild/include/x.h', '#include "y.h"\n')
        w('rebuild/oracles/self_symbols.tsv', 'address\tsymbol\tgrade\tx\n' + ('%s\t%s\tMATCH\t%s\n' % (H, SYM, SYM) if hself else '') + '%s\t?Own_%s@@YAXXZ\tMATCH\tx\n' % (A, A))
        w('rebuild/oracles/reloc_bindings.tsv', 'symbol\ttarget\twitness\n'); os.makedirs(os.path.join(d, 'census')); os.makedirs(os.path.join(d, 'out'))
        w('kit/FILES.tsv', 'path\n'); w('kit/T3_ADD.tsv', 'source\taddress\tunit\treason\n' + ('K\t0x%s\tpick-any debt (copy)\tcopy, emitted by 1 row(s): %s\n' % (H, A) if t3 else ''))
        lv = lambda a: os.path.join(d, 'out', 'lv', a[:2], a[2:4], a, a + '.obj'); hd = lambda a: os.path.join(d, 'out', 'own_head', a + '.obj')
        take = ('?Take@@YAXXZ', b'\x68\0\0\0\0\xc3', ANY, [SYM])   # the home's object refers to its own function, as 0x00431020 does
        rows = [A] + ([H] if inkit else []) + ([B] if third else [])
        if inkit: obj(lv(H), [(SYM, HOME, home, []), take]); obj(hd(H), [(SYM, HOME, homehead, []), take])
        else: obj(os.path.join(d, 'out', 'sd', H + '.obj'), [(SYM, HOME, home, []), take])
        own = ('?Own_%s@@YAXXZ' % A, b'\xe8\0\0\0\0\xc3', NODUP, [SYM] if ref else ['?Other@@YAXXZ'])
        obj(lv(A), [own, (SYM, copy, ANY, [])]); obj(hd(A), [own, (SYM, COPY, NODUP, [])])
        if third: obj(lv(B), [('?Own_%s@@YAXXZ' % B, b'\xc3', NODUP, []), (SYM, third, ANY, [])]); obj(hd(B), [('?Own_%s@@YAXXZ' % B, b'\xc3', NODUP, []), (SYM, third, ANY, [])])
        r = subprocess.run([sys.executable, SCRIPT, 'kit', 'out'] + rows, cwd=d, capture_output=True, text=True,
                           env=dict(os.environ, CENSUS_CACHE=os.path.join(d, 'census'), STRONGDEF_NO_DEFINERS='1', GATE_JOBS='1', S=d))
        self.assertIn('strong-definition pre-check:', r.stdout, r.stderr); return r.returncode, open(os.path.join(d, 'out', 'STRONGDEF.txt')).read()
    def test_debt(self):
        rc, t = self.run_kit(); self.assertEqual(rc, 0, t); self.assertIn('DEBT\t0x%s home' % H, t); self.assertNotIn('CLASH', t)
    def test_identical(self): self.assertEqual(self.run_kit(copy=HOME, t3=False)[0], 0)
    def test_copy_referenced(self):
        rc, t = self.run_kit(ref=True); self.assertEqual(rc, 1); self.assertIn('referenced in 0x' + A, t)
    def test_no_debt_line(self): self.assertEqual(self.run_kit(t3=False)[0], 1)
    def test_home_after_copy(self): self.assertEqual(self.run_kit(order=(B, A, H))[0], 1)
    def test_home_strong(self): self.assertEqual(self.run_kit(home=NODUP)[0], 1)
    def test_no_home_known(self):   # the symbol is no row's self: the pair is read as before, and stops
        rc, t = self.run_kit(hself=False); self.assertEqual(rc, 1); self.assertIn('CLASH\t0x%s selection 1 -> 2 (pickany) v 0x%s' % (A, H), t); self.assertNotIn(' home (', t)
    def test_third_copy_differs(self):   # a third row's copy, not the home: read as before, and stops
        rc, t = self.run_kit(third=b'\xcc\xc3'); self.assertEqual(rc, 1); self.assertIn('v 0x%s (pickany)' % B, t)
    def test_landed_home(self):   # the home is outside the kit: the same three conditions
        rc, t = self.run_kit(inkit=False); self.assertEqual(rc, 0, t); self.assertIn('DEBT\t0x%s home' % H, t)
    def test_landed_home_no_debt_line(self): self.assertEqual(self.run_kit(inkit=False, t3=False)[0], 1)
    def test_landed_home_referenced_copy(self): self.assertEqual(self.run_kit(inkit=False, ref=True)[0], 1)
if __name__ == '__main__': unittest.main()
