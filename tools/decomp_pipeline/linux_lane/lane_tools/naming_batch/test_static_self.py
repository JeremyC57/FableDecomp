#!/usr/bin/env python3
"""respell_batch.static_self: a row whose own self is a file static in its new object may take a name that another address has
(first case 0x00C5C130, sal_levelToGain; 0x00C54AE0 is the other file's copy).
  pass    the self pair, the name defined in the new object with storage class 3 and nothing else of that name
  refuse  the same row with an external self; an external symbol beside the static; a static without a body; a callee pair onto the name
respell_batch.static_callee (2026-12-29, first case C_NTEXT_10, `static int ilog` of three libvorbis files): a callee pair passes only when the name is
one file static of the new object whose body is Fable.exe's at the target, the addresses in its relocated fields included.
The refusal step is the text of build() itself, run on small COFF objects written here. No compiler. Run: python3 test_static_self.py [-v]"""
import contextlib, io, os, re, struct, sys, tempfile, textwrap, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.dont_write_bytecode = True
os.chdir(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(LT)))))
import respell_batch as RB   # noqa: E402
ROW, OTHER, CALLEE = '00c5c130', '00c54ae0', '00c5c200'
NAME, OLD, OLDCALL = '?sal_levelToGain@@YAMH@Z', '?MillibelsToAmplitude_00c5c130@@YAMJ@Z', '?Gain_00c5c200@@YAMH@Z'
EXT, STATIC, WEAK = 2, 3, 105
TEXT = open(RB.__file__, encoding='utf-8').read(); BUILD = TEXT[TEXT.index('\ndef build(a):'):TEXT.index('\ndef assemble(')]
def coff(path, syms):
    """an i386 object with one 1-byte .text section and the symbols (name, section, storage class)"""
    strs = b''; tab = b''
    for name, sec, cls in syms:
        tab += struct.pack('<IIIhHBB', 0, 4 + len(strs), 0, sec, 0x20, cls, 0); strs += name.encode() + b'\0'
    head = struct.pack('<HHIIIHH', 0x14c, 1, 0, 20 + 40 + 1, len(syms), 0, 0)
    sect = struct.pack('<8sIIIIIIHHI', b'.text', 0, 0, 1, 60, 0, 0, 0, 0, 0x60000020)
    with open(path, 'wb') as f: f.write(head + sect + b'\xc3' + tab + struct.pack('<I', 4 + len(strs)) + strs)
@contextlib.contextmanager
def fable_exe(path):
    """FABLE_EXE = path for the block: inretail.load_exe falls back to $S, so an unset variable is not "no Fable.exe\""""
    old = os.environ.get('FABLE_EXE'); os.environ['FABLE_EXE'] = path
    try: yield
    finally:
        if old is None: del os.environ['FABLE_EXE']
        else: os.environ['FABLE_EXE'] = old
def step4():
    """step 4 of build() (the ordinary path), from its comment to the line that reverts the row"""
    a = BUILD.index('        # 4. second-target refusal and one-target X\n'); b = BUILD.index('        if bad: revert(bad); continue\n        # 3. proof', a)
    return compile(textwrap.dedent(BUILD[a:b]), 'step4', 'exec')
class T(unittest.TestCase):
    def run4(self, syms, pairs=None, head=None, body=None):
        """'' when the row goes on, else the refusal. HEAD: the measured (symbol, address) pairs of the row; BODY: static_callee's answer (default: asked, without a Fable.exe)"""
        pairs = pairs or [(OLD, NAME, dict(owner=ROW, target=ROW, X=OLD, P=NAME, self='y'))]
        with tempfile.TemporaryDirectory() as d:
            coff(d + '/new.obj', syms); no = d + '/new.obj'; ns, nsy = RB.objsyms(d + '/new.obj')
            g = dict(vars(RB)); g.update(o=ROW, mp=pairs, P_={ROW + '#self': OLD, ROW: [(OLDCALL, CALLEE)] if head is None else head}, tgt_of={NAME: {OTHER, ROW}}, nsy=nsy, no=no, B={}, wit={},
                                         rows={ROW: 1}, L=[], hand={}, a=type('A', (), {'_vac': []})())
            if body is not None: g['static_callee'] = lambda *_: body
            with contextlib.redirect_stdout(io.StringIO()), fable_exe(d + '/none.exe'): exec(step4(), g)
        return g['bad']
    def refused(self, bad): self.assertEqual(bad, 'second target: %s is already bound at %s' % (NAME, OTHER))
    # 1. the case
    def test_static_self_passes(self): self.assertEqual(self.run4([(NAME, 1, STATIC)]), '')
    # 2. the same row, another symbol table
    def test_external_self_refused(self): self.refused(self.run4([(NAME, 1, EXT)]))
    def test_external_beside_static_refused(self):
        for sec, cls in ((1, EXT), (0, EXT), (0, WEAK)):
            for syms in ([(NAME, 1, STATIC), (NAME, sec, cls)], [(NAME, sec, cls), (NAME, 1, STATIC)]): self.refused(self.run4(syms))
    def test_static_without_a_body_refused(self):
        for sec in (0, -1): self.refused(self.run4([(NAME, sec, STATIC)]))
    def test_name_not_in_the_object_refused(self): self.refused(self.run4([(OLD, 1, STATIC)]))
    # 3. a callee pair, whatever the object says about the name
    def test_callee_refused(self):
        pair = [(OLDCALL, NAME, dict(owner=ROW, target=CALLEE, X=OLDCALL, P=NAME, self='n'))]
        with contextlib.redirect_stdout(io.StringIO()):
            for sec, cls in ((0, EXT), (1, EXT), (1, STATIC)):
                self.assertEqual(self.run4([(NAME, sec, cls)], pair), 'second target: %s is already bound at %s,%s' % (NAME, OTHER, ROW))
    def test_callee_only_at_the_measured_address(self):   # 0x00C9EC20 and 0x00CA17A0 have the same 24 bytes: the body alone does not say which one is called
        pair = lambda t: [(OLDCALL, NAME, dict(owner=ROW, target=t, X=OLDCALL, P=NAME, self='n'))]; st = [(NAME, 1, STATIC)]
        self.assertEqual(self.run4(st, pair(CALLEE), body=True), ''); self.assertTrue(self.run4(st, pair(CALLEE), body=False).startswith('second target: '))
        self.assertTrue(self.run4(st, pair('00c5c300'), body=True).startswith('second target: '))
        self.assertTrue(self.run4(st, pair(CALLEE), head=[], body=True).startswith('second target: '))
        self.assertIn('is bound at 2 targets', self.run4(st, pair(CALLEE), head=[(OLDCALL, CALLEE), (OLDCALL, '00c5c300')], body=True))
    def test_callee_after_static_self_refused(self):   # the self pair's pass does not carry over to the next pair of the row
        pairs = [(OLD, NAME, dict(owner=ROW, target=ROW, X=OLD, P=NAME, self='y')), (OLDCALL, NAME, dict(owner=ROW, target=CALLEE, X=OLDCALL, P=NAME, self='n'))]
        self.assertTrue(self.run4([(NAME, 1, STATIC)], pairs).startswith('second target: '))
    def test_only_the_self_at_head(self):   # each part of "the row's own self at its own address" alone is not enough
        syms = {0: dict(name=NAME, sec=1, cls=STATIC)}; ln = dict(target=ROW, self='y')
        self.assertTrue(RB.static_self(ROW, OLD, NAME, ln, OLD, syms))
        self.assertFalse(RB.static_self(ROW, OLDCALL, NAME, ln, OLD, syms)); self.assertFalse(RB.static_self(ROW, OLD, NAME, ln, '', syms))
        self.assertFalse(RB.static_self(ROW, OLD, NAME, dict(ln, target=CALLEE), OLD, syms)); self.assertFalse(RB.static_self(ROW, OLD, NAME, dict(ln, self='n'), OLD, syms))
    # 4. the --hthin callee loop has the refusal without the exception: it leaves the self pair out before
    def test_hthin_loop(self):
        a = BUILD.index('hcal = []'); b = BUILD.index('hcal.append((old, new, t))', a); s = BUILD[a:b]
        self.assertLess(s.index('if old == hl or'), s.index("bad = 'second target: ")); self.assertNotIn('static_self', s)
        self.assertEqual(len(re.findall(r'\bstatic_self\(', BUILD)), 1)
        self.assertNotIn('static_callee', s); self.assertEqual(len(re.findall(r'\bstatic_callee\(', BUILD)), 1)
class Callee(unittest.TestCase):
    # `static f(): push 1234h's address ; call g ; ret` at 0x00401010; g at 0x00401040, the datum at 0x00402000; the same code but for one byte at 0x00401020
    AT, G, D = 0x401010, 0x401040, 0x402000
    CODE = b'\x68\0\0\0\0\xe8\0\0\0\0\xc3'
    def setUp(self):
        self.d = tempfile.TemporaryDirectory(); self.addCleanup(self.d.cleanup); self.obj = self.d.name + '/o.obj'
        at = lambda a, first=0x68: bytes([first]) + struct.pack('<I', self.D) + b'\xe8' + struct.pack('<i', self.G - a - 10) + b'\xc3'
        code = bytearray(b'\xcc' * 0x100); code[0x10:0x1b] = at(self.AT); code[0x20:0x2b] = at(self.AT + 0x10, 0x90)
        head = bytearray(0x200); struct.pack_into('<I', head, 0x3c, 0x80); struct.pack_into('<H', head, 0x86, 1); struct.pack_into('<H', head, 0x94, 0xe0)
        struct.pack_into('<I', head, 0x80 + 24 + 28, 0x400000); struct.pack_into('<8sIIII', head, 0x80 + 24 + 0xe0, b'.text', 0x100, 0x1000, 0x100, 0x200)
        struct.pack_into('<I', head, 0x80 + 24 + 0xe0 + 36, 0x60000020); exe = self.d.name + '/x.exe'
        with open(exe, 'wb') as f: f.write(head + code)
        c = fable_exe(exe); c.__enter__(); self.addCleanup(c.__exit__, None, None, None)
    def coff(self, syms, code=CODE, rel=((1, 1, 6), (6, 2, 0x14))):
        """one .text section with CODE and the relocations REL (offset, symbol index, type); symbols (name, section, class, type)"""
        strs = b''; tab = b''
        for name, sec, cls, typ in syms: tab += struct.pack('<IIIhHBB', 0, 4 + len(strs), 0, sec, typ, cls, 0); strs += name.encode() + b'\0'
        rp = 60 + len(code); r = b''.join(struct.pack('<IIH', *x) for x in rel)
        with open(self.obj, 'wb') as f:
            f.write(struct.pack('<HHIIIHH', 0x14c, 1, 0, rp + len(r), len(syms), 0, 0) + struct.pack('<8sIIIIIIHHI', b'.text', 0, 0, len(code), 60, rp, 0, len(rel), 0, 0x60000020)
                    + code + r + tab + struct.pack('<I', 4 + len(strs)) + strs)
        return RB.objsyms(self.obj)[1]
    F = [('_f_static', 1, STATIC, 0x20), ('_datum_of_f', 0, EXT, 0), ('_g_called', 0, EXT, 0x20)]
    TG = {'_datum_of_f': {'00402000'}, '_g_called': {'00401040'}, '_f_static': {'00409999'}}
    def ask(self, syms, at=AT, tg=None, **k): return RB.static_callee('_f_static', '%08x' % at, self.obj, self.coff(syms, **k), tg or self.TG)
    def test_passes(self): self.assertTrue(self.ask(self.F))
    def test_other_body(self):
        self.assertFalse(self.ask(self.F, at=self.AT + 0x10)); self.assertFalse(self.ask(self.F, at=0x401013)); self.assertFalse(self.ask(self.F, at=0x700000))
        self.assertFalse(self.ask(self.F, code=self.CODE[:-1] + b'\xc2\x04\x00'))
    def test_other_callee_or_datum(self):
        self.assertFalse(self.ask(self.F, tg=dict(self.TG, _g_called={'00401050'}))); self.assertFalse(self.ask(self.F, tg=dict(self.TG, _datum_of_f={'00402004'})))
        self.assertFalse(self.ask(self.F, tg={'_g_called': {'00401040'}}))   # a symbol without a line
    def test_linkage(self):
        for sec, cls in ((1, EXT), (0, EXT), (0, WEAK), (0, STATIC)): self.assertFalse(self.ask([('_f_static', sec, cls, 0x20)] + self.F[1:]))
        self.assertFalse(self.ask(self.F + [('_f_static', 0, EXT, 0x20)])); self.assertFalse(self.ask(self.F + [self.F[0]])); self.assertFalse(self.ask([('_other_f', 1, STATIC, 0x20)] + self.F[1:]))
    def test_no_exe(self):
        with fable_exe(self.d.name + '/none.exe'): self.assertFalse(self.ask(self.F))
if __name__ == '__main__': unittest.main()
