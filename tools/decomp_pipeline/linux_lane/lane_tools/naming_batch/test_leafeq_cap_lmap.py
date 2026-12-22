#!/usr/bin/env python3
"""test_leafeq_cap_lmap.py: unit tests of the P3 tools patch (coordinator ruling 2026-12-18, EXTRA_RULES "coordinator rulings for P3"):
  L1  kit/lmap.py keys `$L` labels by the leaf's full mangled symbol: a renumbered label of an unchanged leaf is mapped (as before)
  L2  a self respell (the leaf's own name changes) maps nothing without a rename map and maps every label with one (the 0x00548790 case)
  L3  the rename map reader skips the header, `$L` lines and short lines; the CLI takes the optional third argument
  L4  an associative (selection 5) section keys by the leaf it follows, read through the rename map too
  R1  respell_batch.leafeq_plan: a self respell with any number of callee pairs (5 here; the cap was two) gets a leafeq plan
  R2  a binder whose class model changes (no self pair) proves on its unchanged self with any number of call pairs; none when the
      self is itself a call pair or there are no call pairs; two self pairs never
  G1  land_check.sh steps 7c and 7d hand lmap.py the rename map (static check of the script)
Synthetic COFF objects; no compiler. Run: python3 test_leafeq_cap_lmap.py [-v]"""
import atexit, os, shutil, struct, subprocess, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(HERE); KT = os.path.join(LT, 'coordinator', 'kit')
sys.path.insert(0, HERE); sys.path.insert(0, KT); sys.dont_write_bytecode = True
import lmap as LM            # noqa: E402
import respell_batch as RB   # noqa: E402
TMP = tempfile.mkdtemp(prefix='leafeq_cap_lmap_test_'); atexit.register(shutil.rmtree, TMP, True)

def obj(name, sections):
    """a minimal i386 COFF object: sections = [(leaf or None, assoc_to or None, [(label, value)])]; each section gets its section symbol
    (storage class 3, one aux record: selection 2, or 5 with the associated section number), its leaf external at value 0, its labels"""
    syms, strtab = [], bytearray(b'\0\0\0\0')
    def nm(s):
        b = s.encode('latin1')
        if len(b) <= 8: return b.ljust(8, b'\0')
        o = len(strtab); strtab.extend(b + b'\0'); return b'\0\0\0\0' + struct.pack('<I', o)
    for i, (leaf, assoc, labels) in enumerate(sections, 1):
        aux = struct.pack('<IHHIHBB', 0, 0, 0, 0, assoc or 0, 5 if assoc else 2, 0).ljust(18, b'\0')
        syms.append(nm('.text') + struct.pack('<IhHBB', 0, i, 0, 3, 1) + aux)
        if leaf: syms.append(nm(leaf) + struct.pack('<IhHBB', 0, i, 0x20, 2, 0))
        for lab, v in labels: syms.append(nm(lab) + struct.pack('<IhHBB', v, i, 0, 3, 0))
    nsym = sum(len(s) // 18 for s in syms)
    hdr = struct.pack('<HHIIIHH', 0x14c, len(sections), 0, 20 + 40 * len(sections), nsym, 0, 0)
    secs = b''.join(b'.text\0\0\0' + struct.pack('<IIIIIIHHI', 0, 0, 0, 0, 0, 0, 0, 0, 0x60501020) for _ in sections)
    strtab[0:4] = struct.pack('<I', len(strtab)); p = os.path.join(TMP, name); open(p, 'wb').write(hdr + secs + b''.join(syms) + bytes(strtab))
    return p

def mapfile(name, lines):
    p = os.path.join(TMP, name); open(p, 'w').write(''.join(l + '\n' for l in lines)); return p

F, G = '?Get@CThing@@QAEHH@Z', '?GetValueFromProfile@CTextSlider@NUISystem@@MAEXXZ'

class Lmap(unittest.TestCase):
    def test_L1_unchanged_leaf(self):
        h = obj('l1h.obj', [(F, None, [('$LN5', 0x10), ('$LN6', 0x20)])]); n = obj('l1n.obj', [(F, None, [('$LN7', 0x10), ('$LN6', 0x20)])])
        self.assertEqual(LM.lmap(h, n), [('$LN5', '$LN7')])
    def test_L2_self_respell_needs_the_map(self):
        h = obj('l2h.obj', [(F, None, [('$LN5', 0x10), ('$LN6', 0x20)])]); n = obj('l2n.obj', [(G, None, [('$LN7', 0x10), ('$LN8', 0x20)])])
        self.assertEqual(LM.lmap(h, n), [])
        m = mapfile('l2.map', ['old\tnew', F + '\t' + G])
        self.assertEqual(LM.lmap(h, n, m), [('$LN5', '$LN7'), ('$LN6', '$LN8')])
    def test_L3_map_reader_and_cli(self):
        m = mapfile('l3.map', ['old\tnew\taddress\tnote', '$LN5\t$LN9', 'short', F + '\t' + G + '\t00548790\tthe self', '\tx'])
        self.assertEqual(LM.rename_map(m), {F: G})
        h = obj('l3h.obj', [(F, None, [('$LN5', 0x10)])]); n = obj('l3n.obj', [(G, None, [('$LN7', 0x10)])])
        out = subprocess.run([sys.executable, os.path.join(KT, 'lmap.py'), h, n, m], capture_output=True, text=True)
        self.assertEqual((out.returncode, out.stdout), (0, '$LN5\t$LN7\n'))
        out = subprocess.run([sys.executable, os.path.join(KT, 'lmap.py'), h, n], capture_output=True, text=True)
        self.assertEqual((out.returncode, out.stdout), (0, ''))
    def test_L4_associative_section(self):
        h = obj('l4h.obj', [(F, None, []), (None, 1, [('$LN11', 4)])]); n = obj('l4n.obj', [(None, None, []), (G, None, []), (None, 2, [('$LN12', 4)])])
        self.assertEqual(LM.lmap(h, n, mapfile('l4.map', [F + '\t' + G])), [('$LN11', '$LN12')])

def L(x, p, self_='n'): return (x, p, {'self': self_})

class Cap(unittest.TestCase):
    def test_R1_self_with_five_callee_pairs(self):
        mp = [L('?Dtor@CTextSlider@@QAEXXZ', '??1CTextSlider@NUISystem@@UAE@XZ', 'y')] + [L('a%d' % i, 'b%d' % i) for i in range(5)]
        s, c = RB.leafeq_plan(mp, '?Dtor@CTextSlider@@QAEXXZ')
        self.assertEqual(s, ('?Dtor@CTextSlider@@QAEXXZ', '??1CTextSlider@NUISystem@@UAE@XZ')); self.assertEqual(len(c), 5)
    def test_R2_binder(self):
        self.assertEqual(RB.leafeq_plan([L('a1', 'b1'), L('a2', 'b2'), L('a3', 'b3')], 'self')[0], ('self', 'self'))
        self.assertIsNone(RB.leafeq_plan([L('self', 'b1'), L('a2', 'b2')], 'self')[0])
        self.assertIsNone(RB.leafeq_plan([], 'self')[0])
        self.assertIsNone(RB.leafeq_plan([L('a1', 'b1')], '')[0])
        self.assertIsNone(RB.leafeq_plan([L('s1', 't1', 'y'), L('s2', 't2', 'y')], 's1')[0])

class Gate(unittest.TestCase):
    def test_G1_land_check_passes_the_map(self):
        t = open(os.path.join(KT, 'land_check.sh')).read()
        self.assertIn('lmap.py --tables $L/own_head/$a.obj $L/own_new/$a.obj $L/own_new/RENAME_$a.tsv', t)
        self.assertIn('lmap.py $L/own_head/$a.obj $L/own_leq/$a.obj $L/own_leq/lkey_$a.tsv', t)
        self.assertNotIn('len(calls) <= 2', open(os.path.join(HERE, 'respell_batch.py')).read())

if __name__ == '__main__':
    unittest.main()
