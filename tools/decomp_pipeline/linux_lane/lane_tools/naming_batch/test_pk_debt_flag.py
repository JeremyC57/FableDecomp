#!/usr/bin/env python3
"""test_pk_debt_flag.py: unit tests of respell_batch --pk-debt (coordinator ruling 2026-12-18, EXTRA_RULES "unreferenced pick-any debt copy";
first case P3_CTS_1 / 0x00549A00 ~CTextSlider and ??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ):
  P1  read_pkd: header skipped; field count, address shape and emitter == row are refused
  P2  unreferenced_copy: a copy referred to only by its own .debug$F (selection 5, also through a chain) passes; a reference from another
      code section, from a non-associative section, or a symbol the object does not define fails
  P3  pk_debt_check: every condition in turn (no line, emitter is the row, emitter not a catalog row, referenced copy, no // Pick-any: note,
      emitter does not compile, comdat_cmp DIFFERENT) refuses, and only the full set passes (comdat_cmp IDENTICAL on real COFF files)
  P4  the build wiring: the flag is parsed, the excused copy is booked to PK_DEBT.tsv / T3_ADD.tsv only for rows that proved (static checks)
Synthetic COFF objects; no compiler. Run: python3 test_pk_debt_flag.py [-v]"""
import atexit, os, shutil, struct, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.dont_write_bytecode = True
os.chdir(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(LT)))))   # the repo root: respell_batch keys its tool paths on cwd
import respell_batch as RB   # noqa: E402
TMP = tempfile.mkdtemp(prefix='pk_debt_flag_test_'); atexit.register(shutil.rmtree, TMP, True)
COPY = '??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ'; LEAF = '??1CTextSlider@NUISystem@@UAE@XZ'

def obj(name, sections):
    """i386 COFF: sections = [dict(name, leaf, assoc, sel, raw, relocs=[symbol name])]; COMDAT sections get a section symbol with one aux record"""
    syms, strtab, idx = [], bytearray(b'\0\0\0\0'), {}
    def nm(s):
        b = s.encode('latin1')
        if len(b) <= 8: return b.ljust(8, b'\0')
        o = len(strtab); strtab.extend(b + b'\0'); return b'\0\0\0\0' + struct.pack('<I', o)
    for i, s in enumerate(sections, 1):
        aux = struct.pack('<IHHIHBB', len(s['raw']), len(s.get('relocs', [])), 0, 0, s.get('assoc') or 0, s.get('sel', 5 if s.get('assoc') else 2), 0).ljust(18, b'\0')
        syms.append(nm(s['name']) + struct.pack('<IhHBB', 0, i, 0, 3, 1) + aux)
        if s.get('leaf'): idx[s['leaf']] = sum(len(x) // 18 for x in syms); syms.append(nm(s['leaf']) + struct.pack('<IhHBB', 0, i, 0x20, 2, 0))
    for s in sections:   # undefined externals named only by relocations
        for r in s.get('relocs', []):
            if r not in idx: idx[r] = sum(len(x) // 18 for x in syms); syms.append(nm(r) + struct.pack('<IhHBB', 0, 0, 0x20, 2, 0))
    nsym = sum(len(x) // 18 for x in syms); hdr_len = 20 + 40 * len(sections)
    raw_off, body, rel_blobs = hdr_len, b'', []
    for s in sections: body += s['raw']
    rel_off = raw_off + len(body); heads = b''; rp, ro = raw_off, rel_off; relbody = b''
    for s in sections:
        rl = b''.join(struct.pack('<IIH', 4 * k, idx[r], 20) for k, r in enumerate(s.get('relocs', [])))
        ch = 0x42101040 if s['name'].startswith('.debug') else 0x60501020
        heads += s['name'].encode().ljust(8, b'\0') + struct.pack('<IIIIIIHHI', 0, 0, len(s['raw']), rp if s['raw'] else 0, ro if rl else 0, 0, len(s.get('relocs', [])), 0, ch)
        rp += len(s['raw']); ro += len(rl); relbody += rl
    psym = rel_off + len(relbody)
    strtab[0:4] = struct.pack('<I', len(strtab))
    p = os.path.join(TMP, name); open(p, 'wb').write(struct.pack('<HHIIIHH', 0x14c, len(sections), 0, psym, nsym, 0, 0) + heads + body + relbody + b''.join(syms) + bytes(strtab))
    return p

def tu(name, copy_raw=b'\x56\x8b\xf1\xe8\0\0\0\0\x5e\xc3', ref_from_leaf=False, debugf=True, chain=False, copy_ref_from_data=False):
    s = [dict(name='.text', leaf=LEAF, raw=b'\x90' * 8, relocs=[COPY] if ref_from_leaf else []),
         dict(name='.text', leaf=COPY, raw=copy_raw, relocs=['??3@YAXPAX@Z'])]
    if debugf: s.append(dict(name='.debug$F', assoc=2, raw=b'\0' * 16, relocs=[COPY]))
    if chain: s.append(dict(name='.debug$S', assoc=3, raw=b'\0' * 8, relocs=[COPY]))
    if copy_ref_from_data: s.append(dict(name='.rdata', raw=b'\0' * 4, relocs=[COPY], sel=2))
    return obj(name, s)

class ReadPkd(unittest.TestCase):
    def w(self, text):
        p = os.path.join(TMP, 'pkd_%d.tsv' % abs(hash(text))); open(p, 'w').write(text); return p
    def test_P1(self):
        self.assertEqual(RB.read_pkd(self.w('address\tsymbol\temitter\n0x00549A00\t%s\t0054a390\n' % COPY)), ([('00549a00', COPY, '0054a390')], ''))
        self.assertIn('3 tab-separated', RB.read_pkd(self.w('00549a00\t%s\n' % COPY))[1])
        self.assertIn('8-digit', RB.read_pkd(self.w('549a00\t%s\t0054a390\n' % COPY))[1])
        self.assertIn('the row itself', RB.read_pkd(self.w('00549a00\t%s\t00549a00\n' % COPY))[1])

class Unref(unittest.TestCase):
    def test_P2(self):
        self.assertTrue(RB.unreferenced_copy(tu('u1.obj'), COPY))
        self.assertTrue(RB.unreferenced_copy(tu('u2.obj', debugf=False), COPY))
        self.assertTrue(RB.unreferenced_copy(tu('u3.obj', chain=True), COPY))
        self.assertFalse(RB.unreferenced_copy(tu('u4.obj', ref_from_leaf=True), COPY))
        self.assertFalse(RB.unreferenced_copy(tu('u5.obj', copy_ref_from_data=True), COPY))
        self.assertFalse(RB.unreferenced_copy(tu('u6.obj'), '?other@@YAXXZ'))

NOTE = '// Pick-any: %s is unreferenced debt (emitter 0x0054A390)\n' % COPY

class Check(unittest.TestCase):
    def test_P3(self):
        new, same, diff = tu('c_new.obj'), tu('c_same.obj'), tu('c_diff.obj', copy_raw=b'\x56\x8b\xf1\xe8\0\0\0\0\x5e\xc2\x04\x00')
        ent = {'00549a00': {}, '0054a390': {}}
        chk = lambda e=None, src=NOTE, eo=same, n=new: RB.pk_debt_check('00549a00', COPY, n, src, e, ent, lambda r: eo)
        self.assertIn('no --pk-debt line', chk(None))
        self.assertIn('the row itself', chk('00549a00'))
        self.assertIn('not a catalog row', chk('0054a3a0'))
        self.assertIn('referenced from outside', chk('0054a390', n=tu('c_ref.obj', ref_from_leaf=True)))
        self.assertIn('Pick-any', chk('0054a390', src='// no note\n'))
        self.assertIn('does not compile', chk('0054a390', eo=None))
        self.assertIn('IDENTICAL', chk('0054a390', eo=diff))
        self.assertEqual(chk('0054a390'), '')

class BothFlags(unittest.TestCase):
    """--pk-debt and --hthin in one kit: the second writer adds to the first one's tables (account C, C_ENGNAMES_1)"""
    def test_P5(self):
        H = 'address\tsymbol\temitter\n'; d = tempfile.mkdtemp(dir=TMP); p = os.path.join(d, 'PK_DEBT.tsv'); rd = lambda: open(p).read()
        RB.debt_lines(d, 'PK_DEBT.tsv', H, ['a\tx\tb\n'], False); self.assertEqual(rd(), H + 'a\tx\tb\n')
        RB.debt_lines(d, 'PK_DEBT.tsv', H, ['c\ty\td\n', 'a\tx\tb\n', 'c\ty\td\n'], True); self.assertEqual(rd(), H + 'a\tx\tb\nc\ty\td\n')
        RB.debt_lines(d, 'PK_DEBT.tsv', H, ['e\tz\tf\n'], False); self.assertEqual(rd(), H + 'e\tz\tf\n')   # an earlier build's table is replaced
    def test_P5_wiring(self):
        s = open(RB.__file__, encoding='utf-8').read()
        self.assertEqual(s.count("dl], bool(pkd))"), 2); self.assertNotIn("open(os.path.join(out, 'PK_DEBT.tsv'), 'w')", s)

class Wiring(unittest.TestCase):
    def test_P4(self):
        t = open(os.path.join(HERE, 'respell_batch.py')).read()
        self.assertIn("ap.add_argument('--pk-debt', default='')", t)
        self.assertIn("pkd = [d for d in getattr(a, '_pkdebt', []) if d[0] in ok]", t)
        self.assertIn("W('PK_DEBT.tsv', 'address\\tsymbol\\temitter\\n'", t)
        self.assertIn("a._pkdebt[:] = [d for d in a._pkdebt if d[0] != o]", t)
    def test_P6_debt_line_names_the_emitting_row(self):
        # strongdef_check.py reads the emitters of a T3 line from `emitted by N row(s): ...`; without it a debt whose home is a row of the same kit stops there (E1_CLEAR_1)
        import re
        t = open(os.path.join(HERE, 'respell_batch.py')).read(); i = t.index("        W('T3_ADD.tsv', 'source"); j = t.index('for o, s, e, t in pkd])', i) + len('for o, s, e, t in pkd])'); got = []
        exec(t[i:j].strip(), dict(W=lambda n, h, rows: got.extend(rows), kid='K', pkd=[('0067b160', COPY, '00678460', '0045110c')]))
        rx = re.search(r"m = re\.search\(r'([^']*emitted by[^']*)', q\[3\]\)", open(os.path.join(LT, 'coordinator', 'kit', 'strongdef_check.py')).read()).group(1)
        self.assertEqual(got[0][1], '0x0045110C'); self.assertEqual(re.search(rx, got[0][3]).group(1).split(), ['0067b160'])
    def test_P5_booked_copy_is_not_excused(self):
        # a copy with a --pk-debt line goes to pk_debt_check, whatever retired_copy would say of it (first case 0x0055CBE0 ~list<CObserver *>)
        t = open(os.path.join(HERE, 'respell_batch.py')).read()
        lo = t.index('        for g in gained:\n            if (o, g[1]) in PKD'); hi = t.index('        gained = keepr\n')
        body = '\n'.join(l[8:] for l in t[lo:hi].splitlines()); g1, g2 = ('0042ac25', COPY), ('0042ac25', '?other@@YAXXZ')
        class A: _retc = []
        env = dict(gained=[g1, g2], o='0055cbe0', PKD={('0055cbe0', COPY): '0054a390'}, keepr=[], rwhy={}, a=A, retired_copy=lambda o, s, *r: ({s}, ''),
                   mp=0, no=0, B=0, wit=0, P_=0, rows=0, L=0, hand=0)
        exec(body, env)
        self.assertEqual(env['keepr'], [g1]); self.assertEqual([d[1] for d in A._retc], ['?other@@YAXXZ'])
        A._retc = []; env.update(PKD={}, keepr=[]); exec(body, env)
        self.assertEqual(env['keepr'], []); self.assertEqual(len(A._retc), 2)                 # without a line the rows behave as before

if __name__ == '__main__':
    unittest.main()
