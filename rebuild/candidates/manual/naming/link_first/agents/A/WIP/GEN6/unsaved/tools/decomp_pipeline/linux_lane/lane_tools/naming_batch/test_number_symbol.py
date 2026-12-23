#!/usr/bin/env python3
"""test_number_symbol.py: NUMBER_SYMBOL.tsv (kit/number_symbol.py), a retail address typed in as a number that becomes a named symbol.
  A  leafeq.py --number-symbol on small COFF objects and a small image written here: one passing pair, then one change per condition, each with its reason
  C  a constant the new object defines itself (first 0x00C1C220)
  G  the commands land_check step 7d calls (options, grade, used), and that it calls them
  B  the builder: leafeq_plan without a pair, the table lines it adds, the same function and options as the gate
No compiler. Run: python3 test_number_symbol.py [-v]"""
import contextlib, io, os, re, struct, subprocess, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); sys.dont_write_bytecode = True
from test_leafeq_eh import TMP, KT, TEXT, coff, mapfile   # noqa: E402
import number_symbol as NS    # noqa: E402
import respell_batch as RB    # noqa: E402
ROW, NUM, OTHER, LEAF, F = '00401010', '00403010', '00403020', '?Get@CThing@@SIABVCStr@@XZ', '?f@@YAXXZ'
SYM, NAME = '?NAME@?A0x11112222@@3VCStr@@A', '?NAME@?A0x@@3VCStr@@A'   # the hash differs between kit, builder and gate
CONST, CNUM = '?Table@@3QBMB', '00402008'; BLOCK = struct.pack('<3f', -10000.0, 1.0, 2.0)
V = lambda x: struct.pack('<I', int(x, 16))
def fn(num): return b'\xb8' + num + b'\xe8\0\0\0\0\xc3'
def exe(num=NUM, row=ROW, block=BLOCK, rdata=0x40000040, name='x.exe', code=None):
    """an image at 0x400000: .text at 0x1000, .rdata at 0x2000 (the constant), .data at 0x3000"""
    d = bytearray(0x1000); d[0:2] = b'MZ'; struct.pack_into('<I', d, 0x3c, 0x80); struct.pack_into('<4sHH', d, 0x80, b'PE\0\0', 0x14c, 3); struct.pack_into('<H', d, 0x94, 0xe0); struct.pack_into('<I', d, 0x80 + 52, 0x400000)
    for i, (n, va, ch) in enumerate(((b'.text', 0x1000, 0x60000020), (b'.rdata', 0x2000, rdata), (b'.data', 0x3000, 0xc0000040))):
        struct.pack_into('<8sIIII', d, 0x80 + 24 + 0xe0 + 40 * i, n, 0x200, va, 0x200, 0x400 + 0x200 * i); struct.pack_into('<I', d, 0x80 + 24 + 0xe0 + 40 * i + 36, ch)
    c = code or fn(V(num)); o = 0x400 + int(row, 16) - 0x401000; d[o:o + len(c)] = c; o = 0x600 + int(CNUM, 16) - 0x402000; d[o:o + len(block)] = block
    p = os.path.join(TMP, name); open(p, 'wb').write(d); return p
def head(num=NUM, pre=b'', rel=()):
    """(sections, symbols): the row's function, with pre bytes of another function before it"""
    k = len(pre); s = [dict(name='.text', ch=TEXT, raw=pre + fn(V(num)), rel=sorted([(k + 6, F, 20)] + list(rel)), sel=1)]
    return s, ([('?before@@YAXXZ', 1, 0, 2, 0x20)] if pre else []) + [(LEAF, 1, k, 2, 0x20), (F, 0, 0, 2, 0x20), (SYM, 0, 0, 2, 0), ('?Other@@3HA', 0, 0, 2, 0)]
def new(sym=SYM, pre=b'', typ=6, at=1, field=bytes(4)):
    s, y = head(pre=pre); k = len(pre); s[0]['raw'] = pre + fn(field)
    if sym: s[0]['rel'] = sorted(s[0]['rel'] + [(k + at, sym, typ)])
    return s, y
def kit(*lines, h='\t'.join(NS.HEAD), rows=(ROW,)):
    d = tempfile.mkdtemp(dir=TMP); open(d + '/NUMBER_SYMBOL.tsv', 'w').write('\n'.join([h] + ['\t'.join(l) for l in lines]) + '\n'); open(d + '/rows.txt', 'w').write('\n'.join(rows) + '\n'); return d
LINE = (ROW, '1', NUM, '?NAME@?A0x99998888@@3VCStr@@A'); BIND = (('?NAME@?A0x55556666@@3VCStr@@A', NUM), ('?Other@@3HA', OTHER)); LOG = 'LEAFEQ_NUMBER_SYMBOL %s +0x1: 0x%s -> %s' % (ROW, NUM, NAME)
def table(b):
    p = os.path.join(TMP, 'bind'); open(p, 'w').write('symbol\ttarget\taddress\n' + ''.join('%s\t%s\t-\n' % x for x in b)); return p
class Case(unittest.TestCase):
    def go(self, d=None, h=None, n=None, x=None, b=BIND, opts=(), leaf=LEAF, m=()):
        a, c = coff('nh.obj', *(h or head())), coff('nn.obj', *(n or new()))
        r = subprocess.run([sys.executable, os.path.join(KT, 'leafeq.py')] + list(opts) + ['--number-symbol', d or kit(LINE), ROW, x or exe(), table(b), a, c, LEAF, leaf, mapfile('nm', m)], capture_output=True, text=True); return r.returncode, r.stdout + r.stderr
    def passes(self, r, *log): self.assertEqual(r[0], 0, r[1]); [self.assertIn(l + '\n', r[1]) for l in log or (LOG, 'LEAFEQ_NUMBER_SYMBOL lines used: 1 of 1')]; self.assertTrue(r[1].splitlines()[-1].startswith('LEAFEQ PASS ('))
    def refused(self, r, why): self.assertEqual(r[0], 1, r[1]); self.assertIn(why, r[1]); self.assertIn('LEAFEQ_NUMBER_SYMBOL lines used: 0 of 1', r[1]); self.assertTrue(r[1].splitlines()[-1].startswith('LEAFEQ FAIL'), r[1]); self.assertNotIn(LOG, r[1])
class Accept(Case):
    def test_accepted(self): self.passes(self.go()); self.passes(self.go(opts=('--retail-addr', ROW))); self.passes(self.go(d=kit(LINE[:1] + ('0x1',) + LINE[2:])))
    def test_needed(self):   # without the option, and with a file that names another row
        a, c = coff('nh.obj', *head()), coff('nn.obj', *new()); r = subprocess.run([sys.executable, os.path.join(KT, 'leafeq.py'), a, c, LEAF, LEAF], capture_output=True, text=True); self.assertEqual(r.returncode, 1); self.assertIn('bytes differ', r.stdout)
        r = self.go(kit(('00401020',) + LINE[1:])); self.assertEqual(r[0], 1); self.assertIn('bytes differ', r[1]); self.assertNotIn('LEAFEQ_NUMBER_SYMBOL', r[1])
    def test_with_a_renamed_self_and_callee(self):
        n = new(); n[0][0]['rel'][1] = (6, '?g@@YAXXZ', 20); n[1][0] = ('?New@CThing@@SIABVCStr@@XZ',) + n[1][0][1:]; n[1].append(('?g@@YAXXZ', 0, 0, 2, 0x20))
        self.passes(self.go(n=n, leaf='?New@CThing@@SIABVCStr@@XZ', m=((F, '?g@@YAXXZ'),))); r = self.go(n=n, leaf='?New@CThing@@SIABVCStr@@XZ'); self.assertEqual(r[0], 1); self.assertIn('relocations differ', r[1])
    def test_a_function_that_is_not_first_in_its_section(self):
        p = b'\x33\xc0\xc3'; self.passes(self.go(h=head(pre=p), n=new(pre=p)))
        for off in ('9', '8', '20'): self.refused(self.go(d=kit(LINE[:1] + (off,) + LINE[2:])), '+0x%s: outside the row\'s function' % off)
        h, n = head(pre=p), new(pre=p)   # a number in the function behind the row's own
        for o in (h, n): o[1][1], o[1][0] = (LEAF, 1, 0, 2, 0x20), ('?after@@YAXXZ', 1, 3, 2, 0x20)
        self.refused(self.go(d=kit(LINE[:1] + ('4',) + LINE[2:]), h=h, n=n), '+0x4: outside the row\'s function')
    def test_1_the_number_at_head(self):
        h = head(OTHER); self.refused(self.go(h=h), 'HEAD\'s object does not hold 0x%s there' % NUM); self.refused(self.go(d=kit(LINE[:1] + ('2',) + LINE[2:])), 'HEAD\'s object does not hold')
    def test_1_a_relocation_at_head(self):
        for o in (1, 2, 4): self.refused(self.go(h=head(rel=[(o, '?Other@@3HA', 6)])), 'HEAD has a relocation on the four bytes')
        h = head(rel=[(1, '?Other@@3HA', 6)]); h[0][0]['raw'] = b'\0' + h[0][0]['raw'][1:]; self.refused(self.go(h=h), 'HEAD has a relocation on the four bytes')
    def test_2_the_number_in_the_exe(self):
        self.refused(self.go(x=exe(OTHER, name='y.exe')), 'Fable.exe does not hold 0x%s there' % NUM); self.refused(self.go(x=exe(row='00401011', name='y.exe')), 'Fable.exe does not hold'); self.refused(self.go(x=os.path.join(TMP, 'none.exe')), 'Fable.exe holds no bytes at 0x00401011')
        e = os.path.join(TMP, 'empty.exe'); open(e, 'wb').close(); self.refused(self.go(x=e), 'Fable.exe holds no bytes')
    def test_3_no_relocation_in_the_new_object(self): self.refused(self.go(n=head()), 'the new object has not one relocation there: none'); self.refused(self.go(n=new(sym='')), 'the new object has not one relocation there: none')
    def test_3_at_another_place(self): self.refused(self.go(n=new(at=2)), 'not one relocation there: +0x2'); n = new(); n[0][0]['rel'].insert(1, (3, '?Other@@3HA', 6)); self.refused(self.go(n=n), 'not one relocation there: +0x1, +0x3')
    def test_3_not_dir32(self):
        for t in (7, 20): self.refused(self.go(n=new(typ=t)), 'of type %d, not DIR32' % t)
    def test_3_another_symbol(self):
        self.refused(self.go(n=new(sym='?Other@@3HA')), 'the new object names ?Other@@3HA there, not ' + NAME)
        s = '?NAME@@3VCStr@@A'; n = new(sym=s); n[1].append((s, 0, 0, 2, 0)); self.refused(self.go(n=n, b=BIND + ((s, NUM),)), 'names %s there, not %s' % (s, NAME))   # not the anonymous namespace
    def test_3_an_addend(self): self.refused(self.go(n=new(field=b'\x04\0\0\0')), 'the field of the new object holds an addend'); self.refused(self.go(n=new(field=V(NUM))), 'the field of the new object holds an addend')
    def test_4_the_binding(self):
        self.refused(self.go(b=BIND[1:]), '%s stands for no address after the kit' % NAME); self.refused(self.go(b=((SYM, OTHER),)), 'stands for %s after the kit, not for 0x%s alone' % (OTHER, NUM))
        self.refused(self.go(b=BIND + (('?NAME@?A0x77778888@@3VCStr@@A', OTHER),)), 'stands for %s %s after the kit' % (NUM, OTHER))   # one name of two files
    def test_5_the_symbol_is_undefined(self):
        for y in ((SYM, -1, int(NUM, 16), 2, 0), (SYM, 0, 4, 2, 0), (SYM, 0, 0, 105, 0)): n = new(); n[1][2] = y; self.refused(self.go(n=n), 'no undefined external')
        for name, ch in (('.bss', 0xc0301080), ('.data', 0xc0301040)): n = new(); n[0].append(dict(name=name, ch=ch, raw=bytes(4), rel=[], sel=0)); n[1][2] = (SYM, 2, 0, 3, 0); self.refused(self.go(n=n), 'in a section that can be written')
        n = new(sym=F); self.refused(self.go(d=kit(LINE[:3] + (F,)), n=(n[0], [(F, 1, 0, 2, 0x20) if q[0] == F else q for q in n[1]]), b=((F, NUM),)), 'not as initialised data')
    def test_everything_else_has_to_be_equal(self):
        def by(k): n = new(); n[0][0]['raw'] = n[0][0]['raw'][:k] + b'\x77' + n[0][0]['raw'][k + 1:]; return n
        for k in (0, 5, 7, 10): r = self.go(n=by(k)); self.assertEqual(r[0], 1, r[1]); self.assertIn('bytes differ', r[1]); self.assertIn(LOG, r[1])
        for f in (lambda q: q.__setitem__(1, (6, '?Other@@3HA', 20)), lambda q: q.__setitem__(1, (6, F, 6)), lambda q: q.pop()): n = new(); f(n[0][0]['rel']); r = self.go(n=n); self.assertEqual(r[0], 1, r[1]); self.assertIn('relocations differ', r[1])
        n = new(); n[0][0]['ch'] = 0x60101024; r = self.go(n=n); self.assertEqual(r[0], 1); self.assertIn('characteristics', r[1])
    TWO = b'\xb8' + V(NUM) + b'\xb9' + V(OTHER) + b'\xc3'
    def two(self):
        h, n = head(), new(); h[0][0].update(raw=self.TWO, rel=[]); n[0][0].update(raw=b'\xb8\0\0\0\0\xb9\0\0\0\0\xc3', rel=[(1, SYM, 6), (6, '?Other@@3HA', 6)]); return dict(h=h, n=n, x=exe(name='z.exe', code=self.TWO))
    def test_two_places(self):
        self.passes(self.go(kit(LINE, (ROW, '6', OTHER, '?Other@@3HA')), **self.two()), LOG, 'LEAFEQ_NUMBER_SYMBOL %s +0x6: 0x%s -> ?Other@@3HA' % (ROW, OTHER), 'LEAFEQ_NUMBER_SYMBOL lines used: 2 of 2')
        r = self.go(kit(LINE), **self.two()); self.assertEqual(r[0], 1); self.assertIn('lines used: 1 of 1', r[1]); self.assertIn('bytes differ', r[1]); self.assertIn('relocations differ', r[1])   # a place without a line
        r = self.go(kit(LINE, (ROW, '6', NUM, NAME)), **self.two()); self.assertEqual(r[0], 1); self.assertIn('lines used: 1 of 2', r[1])
    def test_malformed(self):
        for d in (kit(LINE, h='address\toffset'), kit(LINE, LINE), kit(LINE, LINE[:1] + ('3',) + LINE[2:]), kit(LINE, LINE[:3]), kit(LINE, LINE[:3] + ('',)), kit(LINE, LINE[:1] + ('-1',) + LINE[2:]), kit(LINE, LINE[:2] + ('0x403010',) + LINE[3:]), kit((ROW.replace('0', 'A'),) + LINE[1:], LINE)):
            self.assertEqual(self.go(d)[0], 1); self.assertNotEqual(NS.options(d, ROW, 'x', 'b')[1], ''); self.assertTrue(NS.read(d)[1])
    def test_never_with_eh(self):
        for o in (['--eh', '--funclet', '0x0'], ['--number-symbol', 'k', ROW, 'x', 'b', '--eh', '--funclet', '0x0'], ['--eh', '--funclet', '0x0', '--number-symbol', 'k', ROW, 'x', 'b']):
            r = subprocess.run([sys.executable, os.path.join(KT, 'leafeq.py')] + o + (['--number-symbol', 'k', ROW, 'x', 'b'] if 'k' not in o else []) + ['a', 'b', LEAF, LEAF], capture_output=True, text=True); self.assertEqual(r.returncode, 2, r.stderr)
class Constant(Case):
    def obj(self, raw=BLOCK, ch=0x40301040, rel=(), pre=b'', more=()):
        s, y = new(sym=CONST); s.append(dict(name='.rdata', ch=ch, raw=pre + raw, rel=list(rel), sel=0)); return s, y + [(CONST, 2, len(pre), 3, 0)] + list(more)
    def c(self, x=None, **k): return self.go(kit((ROW, '1', CNUM, CONST)), h=head(CNUM), n=self.obj(**k), x=x or exe(CNUM, name='c.exe'), b=((CONST, CNUM),))
    def test_accepted(self):
        w = 'LEAFEQ_NUMBER_SYMBOL %s +0x1: 0x%s -> %s, a constant of the object: %%d bytes, equal in Fable.exe' % (ROW, CNUM, CONST); self.passes(self.c(), w % 12)
        self.passes(self.c(pre=b'\x01\x02\x03\x04'), w % 12); self.passes(self.c(raw=BLOCK + b'abcd', more=[('?next@@3HB', 2, 12, 3, 0)]), w % 12)   # its own bytes only
    def test_another_byte(self):
        for i in (0, 5, 11): self.refused(self.c(raw=BLOCK[:i] + b'\x99' + BLOCK[i + 1:]), 'differs from Fable.exe at byte %d of 12' % i)
        self.refused(self.c(raw=BLOCK + b'\x01\0\0\0'), 'differs from Fable.exe at byte 12 of 16'); self.refused(self.c(raw=b''), 'with 0 bytes'); self.refused(self.c(raw=BLOCK + bytes(0x400)), 'cannot be read in Fable.exe')
    def test_the_section(self):
        self.refused(self.c(ch=0xc0301040), 'can be written: a variable of its own'); self.refused(self.c(ch=0x60501020), 'not as initialised data'); self.refused(self.c(ch=0x40301080), 'not as initialised data')
        self.refused(self.c(x=exe(CNUM, rdata=0xc0000040, name='w.exe')), 'Fable.exe has it in a section that can be written')
    def test_a_relocation_in_it(self): self.refused(self.c(rel=[(4, '?Other@@3HA', 6)]), 'with a relocation inside')
class Gate(unittest.TestCase):
    def main(self, *a):
        b = io.StringIO()
        with contextlib.redirect_stdout(b), contextlib.redirect_stderr(io.StringIO()): return NS.main(list(a)), b.getvalue().strip()
    def test_options(self):
        d = kit(LINE); self.assertEqual(self.main('options', d, ROW, 'x', 'b', ''), (0, '--number-symbol %s %s x b' % (d, ROW))); self.assertEqual(self.main('options', d, '00401020', 'x', 'b', ''), (0, '')); self.assertEqual(self.main('options', d, '00401020', 'x', 'b', '--eh'), (0, ''))
        self.assertEqual(self.main('options', TMP, ROW, 'x', 'b')[0], 0); r = self.main('options', d, ROW, 'x', 'b', '--eh --funclet 0x8'); self.assertEqual(r[0], 1); self.assertIn('an EH funclet row', r[1]); self.assertEqual(self.main('options', kit(LINE[:2]), '00401020', 'x', 'b')[0], 1)
        for a in ((), ('options', d), ('grade', 'MATCH', 'MATCH'), ('used', d), ('x', d, ROW, 'x')): self.assertEqual(self.main(*a)[0], 2)
    def test_grade(self):
        p = os.path.join(TMP, 'log'); g = lambda h, n, t: (open(p, 'w').write(t), self.main('grade', h, n, p)[0])[1]; yes = LOG + '\nLEAFEQ PASS (x)\n'; no = 'LEAFEQ_NUMBER_SYMBOL lines used: 0 of 1\nLEAFEQ PASS (x)\n'
        for h, n, t, w in (('MATCH', 'RELOCATION_MATCH', yes, 0), ('RELOCATION_MATCH', 'RELOCATION_MATCH', yes, 0), ('MATCH', 'MATCH', yes, 1), ('RELOCATION_MATCH', 'MATCH', yes, 1), ('none', 'RELOCATION_MATCH', yes, 1), ('DIFFER(3v4)', 'RELOCATION_MATCH', yes, 1), ('MATCH', 'none', yes, 1),
                           ('MATCH', 'RELOCATION_MATCH', no, 1), ('MATCH', 'MATCH', no, 0), ('MATCH', 'RELOCATION_MATCH', '', 1)): self.assertEqual(g(h, n, t), w, (h, n, t))
    def used(self, d, log=LOG, last='LEAFEQ PASS (11 bytes)'):
        l = tempfile.mkdtemp(dir=TMP)
        if log is not None: open(l + '/LEAFEQ_%s.txt' % ROW, 'w').write(log + '\n' + last + '\n')
        return self.main('used', d, l)
    def test_every_line_used(self):
        self.assertEqual(self.used(kit(LINE)), (0, 'NUMBER_SYMBOL.tsv: 1 of 1 lines used')); self.assertEqual(self.used(kit(LINE), LOG + ', a constant of the object: 84 bytes, equal in Fable.exe')[0], 0)
        for r in (self.used(kit(LINE), None), self.used(kit(LINE), last='LEAFEQ FAIL (x)'), self.used(kit(LINE), LOG + 'x'), self.used(kit(LINE), LOG.replace(NUM, OTHER))): self.assertEqual(r[0], 1); self.assertIn('the line was not used', r[1]); self.assertIn('0 of 1 lines used', r[1])
        r = self.used(kit(LINE, (ROW, '6', OTHER, '?Other@@3HA'))); self.assertEqual(r[0], 1); self.assertIn('+0x6: the line was not used', r[1]); r = self.used(kit(LINE, rows=('00401020',))); self.assertEqual(r[0], 1); self.assertIn('is no row of the kit', r[1])
    def test_land_check(self):
        t = open(os.path.join(KT, 'land_check.sh'), encoding='utf-8').read(); g = t[t.index('\nstep 7d\n'):t.index('\nstep 7b\n')]; self.assertIn(' number_symbol.py ', t[:t.index('\nstep 0\n')]); i = g.index
        self.assertLess(i('$KT/funclet_row.py'), i('$KT/number_symbol.py options $NR $a $L/own_leq/exe rebuild/oracles/reloc_bindings.tsv "$EH"')); self.assertLess(i('LEQ="$LEQ $NS"'), i('$KT/leafeq.py $LEQ ')); self.assertLess(i('$KT/leafeq.py $LEQ '), i('$KT/number_symbol.py grade '))
        self.assertIn('|| stop "leafeq $a: $NS"', g); self.assertEqual(re.findall(r'[^\n;]*\$FABLE_EXE[^\n;]*', g), [' ln -sfn "$FABLE_EXE" $L/own_leq/exe']); self.assertRegex(g, r'number_symbol\.py grade "\$\{hg:-none\}" "\$\{ng:-none\}" \$L/LEAFEQ_\$a\.txt \|\| stop '); e = g[i('done < $L/own_leq/plan.tsv'):]; self.assertIn('$KT/number_symbol.py used $NR $L', e); self.assertIn('stop "NUMBER_SYMBOL.tsv"', e)
        self.assertTrue(re.search(r"^if \[ -f \$NR/NUMBER_SYMBOL\.tsv \]; then python3 \$KT/number_symbol\.py used", e, re.M))   # also when the kit has no LEAFEQ.tsv line at all
class Builder(unittest.TestCase):
    def test_plan(self):
        S = '?s@@YAXXZ'; self.assertEqual(RB.leafeq_plan([], S), (None, [])); self.assertEqual(RB.leafeq_plan([], S, True), ((S, S), [])); self.assertEqual(RB.leafeq_plan([], '', True), (None, []))
        self.assertEqual(RB.leafeq_plan([(S, 'n', dict(self='y'))], S, True), ((S, 'n'), [])); self.assertEqual(RB.leafeq_plan([('a', 'b', {})], S, True), ((S, S), [('a', 'b')]))
    def test_table_lines(self):
        n = {ROW: [(ROW, 1, NUM, NAME), (ROW, 6, OTHER, '?Other@@3HA')], '00401020': [('00401020', 1, NUM, NAME)]}; a = lambda ok, tab=(), tch=(): [c[:4] for c in RB.number_adds(n, ok, set(tab), list(tch))]
        self.assertEqual(a([ROW, '00401020']), [('add', NAME, NUM, ROW), ('add', '?Other@@3HA', OTHER, ROW)]); self.assertEqual(a([]), []); self.assertEqual(a(['00401020']), [('add', NAME, NUM, '00401020')])
        self.assertEqual(a([ROW], [(SYM, NUM)]), [('add', '?Other@@3HA', OTHER, ROW)]); self.assertEqual(a([ROW], [(SYM, NUM)], [('add', '?Other@@3HA', OTHER, 'x', '')]), []); self.assertEqual(len(a([ROW], [(SYM, OTHER)])), 2)
    def test_one_rule_in_builder_and_gate(self):
        t = open(RB.__file__, encoding='utf-8').read(); self.assertIn('NUMBER_SYMBOL.tsv', RB.AUTHOR_FILES); self.assertIn("nopt, why = NUM.options(nd, o, ", t); self.assertIn("'--retail-addr', o] + nopt + [ho, no, selfm[0], selfm[1], lf]", t); self.assertIn("'leafeq_site.py', 'number_symbol.py',", t)
        self.assertIn("'RELOCATION_MATCH' if o in getattr(a, '_num', {}) else hgrade", t); self.assertLess(t.index('lost = sorted(set(num) - set(ok))'), t.index('    assemble(a, ent, L, ok'))
if __name__ == '__main__': unittest.main(warnings='ignore')
