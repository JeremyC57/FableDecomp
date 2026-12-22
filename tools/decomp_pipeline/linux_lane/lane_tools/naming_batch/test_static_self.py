#!/usr/bin/env python3
"""respell_batch.static_self: a row whose own self is a file static in its new object may take a name that another address has
(first case 0x00C5C130, sal_levelToGain; 0x00C54AE0 is the other file's copy).
  pass    the self pair, the name defined in the new object with storage class 3 and nothing else of that name
  refuse  the same row with an external self; an external symbol beside the static; a static without a body; a callee pair onto the name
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
def step4():
    """step 4 of build() (the ordinary path), from its comment to the line that reverts the row"""
    a = BUILD.index('        # 4. second-target refusal and one-target X\n'); b = BUILD.index('        if bad: revert(bad); continue\n        # 3. proof', a)
    return compile(textwrap.dedent(BUILD[a:b]), 'step4', 'exec')
class T(unittest.TestCase):
    def run4(self, syms, pairs=None):
        """'' when the row goes on, else the refusal"""
        pairs = pairs or [(OLD, NAME, dict(owner=ROW, target=ROW, X=OLD, P=NAME, self='y'))]
        with tempfile.TemporaryDirectory() as d:
            coff(d + '/new.obj', syms); ns, nsy = RB.objsyms(d + '/new.obj')
        g = dict(vars(RB)); g.update(o=ROW, mp=pairs, P_={ROW + '#self': OLD, ROW: [(OLDCALL, CALLEE)]}, tgt_of={NAME: {OTHER, ROW}}, nsy=nsy, B={}, wit={},
                                     rows={ROW: 1}, L=[], hand={}, a=type('A', (), {'_vac': []})())
        with contextlib.redirect_stdout(io.StringIO()): exec(step4(), g)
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
if __name__ == '__main__': unittest.main()
