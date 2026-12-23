#!/usr/bin/env python3
"""test_lmap_goto.py: kit/lmap.py maps a goto label `$<identifier>$<number>` by its place, with the identifier equal on both sides (0x00689DF0).
Each case builds two small COFF objects, maps them with lmap.py and compares the leaf with leafeq.py, as land_check step 7d does.
Synthetic objects; no compiler. Run: python3 test_lmap_goto.py [-v]"""
import atexit, os, shutil, struct, subprocess, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__))
KT = os.environ.get('LMAP_KIT') or next(d for d in (os.path.join(os.path.dirname(HERE), 'coordinator', 'kit'), HERE) if os.path.exists(os.path.join(d, 'lmap.py')))
LQ = os.environ.get('LEAFEQ') or os.path.join(KT, 'leafeq.py')
sys.dont_write_bytecode = True; sys.path.insert(0, KT)
if os.environ.get('LMAP_COORD'): sys.path.insert(0, os.environ['LMAP_COORD'])
import lmap as LM   # noqa: E402
TMP = tempfile.mkdtemp(prefix='lmap_goto_test_'); atexit.register(shutil.rmtree, TMP, True)
F, CODE, DATA = '?ProcessInput@CInput@@QAEXH@Z', 0x60501020, 0xC0301040

def obj(name, labels, target, ch=CODE):
    """one object: section 1 `.text` holds the leaf F (32 bytes, one DIR32 relocation at +4 to `target`); section 2 has the characteristics
    `ch`. labels = [(name, value, section, storage class, type)]"""
    syms, strtab, index = [], bytearray(b'\0\0\0\0'), {}
    def nm(s):
        b = s.encode('latin1')
        if len(b) <= 8: return b.ljust(8, b'\0')
        o = len(strtab); strtab.extend(b + b'\0'); return b'\0\0\0\0' + struct.pack('<I', o)
    def add(s, v, sec, typ, cls, aux=b''): index[s] = sum(len(x) // 18 for x in syms); syms.append(nm(s) + struct.pack('<IhHBB', v, sec, typ, cls, len(aux) // 18) + aux)
    for i in (1, 2): add('.sec%d' % i, 0, i, 0, 3, struct.pack('<IHHIHBB', 32, 0, 0, 0, 0, 2, 0).ljust(18, b'\0'))
    add(F, 0, 1, 0x20, 2)
    for l in labels: add(l[0], l[1], l[2], l[4], l[3])
    raw, hs = b'\x90' * 32, 20 + 80; rel = struct.pack('<IIH', 4, index[target], 6); psym = hs + 64 + len(rel)
    sec = lambda n, r, rp, nr, c: n.ljust(8, b'\0') + struct.pack('<IIIIIIHHI', 0, 0, 32, r, rp, 0, nr, 0, c)
    strtab[0:4] = struct.pack('<I', len(strtab)); p = os.path.join(TMP, name)
    open(p, 'wb').write(struct.pack('<HHIIIHH', 0x14c, 2, 0, psym, sum(len(s) // 18 for s in syms), 0, 0) + sec(b'.text', hs, hs + 64, 1, CODE)
                        + sec(b'.two', hs + 32, 0, 0, ch) + raw + raw + rel + b''.join(syms) + bytes(strtab))
    return p

def lab(name, value=0x10, sec=1, cls=3, typ=0): return (name, value, sec, cls, typ)

class Goto(unittest.TestCase):
    def check(self, head, new, pairs, passes, ch=CODE):
        """head / new: lists of labels, the first is the relocation's target"""
        i = self.id().rsplit('.', 1)[1]; h, n = obj(i + 'h.obj', head, head[0][0], ch), obj(i + 'n.obj', new, new[0][0], ch)
        self.assertEqual(sorted(LM.lmap(h, n)), sorted(pairs))
        m = os.path.join(TMP, i + '.map'); open(m, 'w').write('old\tnew\n' + ''.join('%s\t%s\n' % p for p in pairs))
        r = subprocess.run([sys.executable, LQ, h, n, F, F, m], capture_output=True, text=True)
        self.assertEqual('LEAFEQ PASS' in r.stdout.strip().splitlines()[-1], passes, r.stdout + r.stderr); self.assertEqual(r.returncode == 0, passes)
    def test_number_differs(self):
        self.check([lab('$again$41')], [lab('$again$50')], [('$again$41', '$again$50')], True)
    def test_number_equal(self):
        self.check([lab('$again$41')], [lab('$again$41')], [], True)
    def test_identifier_differs(self):
        self.check([lab('$again$41')], [lab('$done$50')], [], False)
    def test_place_differs(self):
        self.check([lab('$again$41', 0x10)], [lab('$again$50', 0x14)], [], False)
    def test_two_labels_change_places(self):
        self.check([lab('$a$1', 0x10), lab('$b$2', 0x14)], [lab('$b$3', 0x10), lab('$a$4', 0x14)], [], False)
    def test_beside_an_l_label_at_one_place(self):
        self.check([lab('$again$41'), lab('$L7')], [lab('$again$50'), lab('$L9')], [('$L7', '$L9'), ('$again$41', '$again$50')], True)
    def test_l_target_never_becomes_a_goto_label(self):
        self.check([lab('$L7')], [lab('$Lost$9')], [], False)
    def test_identifier_that_starts_with_l(self):   # `$Lost$5` starts with `$L`, but the identifier has to stay equal
        self.check([lab('$Lost$5')], [lab('$Last$6')], [], False)
        self.check([lab('$Lost$5')], [lab('$Lost$6')], [('$Lost$5', '$Lost$6')], True)
    def test_external_symbol(self):
        self.check([lab('$again$41', cls=2)], [lab('$again$50', cls=2)], [], False)
    def test_static_function(self):
        self.check([lab('$again$41', typ=0x20)], [lab('$again$50', typ=0x20)], [], False)
    def test_static_datum(self):
        self.check([lab('$again$41', sec=2)], [lab('$again$50', sec=2)], [], False, DATA)
    def test_undefined_symbol(self):
        self.check([lab('$again$41', 0, 0, 2)], [lab('$again$50', 0, 0, 2)], [], False)
    def test_string_literal(self):
        self.check([lab('$SG41', sec=2)], [lab('$SG50', sec=2)], [], False, DATA)
    def test_one_identifier_twice_at_one_place(self):
        self.check([lab('$again$41'), lab('$again$42')], [lab('$again$50'), lab('$again$51')], [], False)
    def test_map_reader_skips_goto_lines(self):
        m = os.path.join(TMP, 'r.map'); open(m, 'w').write('old\tnew\n$again$41\t$again$50\n$L1\t$L2\n%s\t?G@@YAXXZ\n' % F); self.assertEqual(LM.rename_map(m), {F: '?G@@YAXXZ'})

if __name__ == '__main__':
    unittest.main()
