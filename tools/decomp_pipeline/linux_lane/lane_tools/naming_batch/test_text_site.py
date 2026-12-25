#!/usr/bin/env python3
"""test_text_site.py: TEXT_SITE.tsv (kit/text_site.py), a text constant at HEAD at a place where Fable.exe holds a named variable (owner, 2026-12-25).
  A  leafeq.py --text-site on small COFF objects and a small image: the passing pair, then what has to stay refused, one change per condition, each with its reason
  G  the commands land_check step 7d calls (options, grade, used), and that it calls them; the builder uses the same functions
No compiler. Run: python3 test_text_site.py [-v]"""
import contextlib, io, os, re, subprocess, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); sys.dont_write_bytecode = True
from test_leafeq_eh import TMP, KT, TEXT, coff, mapfile   # noqa: E402
from test_number_symbol import exe, V, ROW   # noqa: E402
import text_site as TS    # noqa: E402
import respell_batch as RB    # noqa: E402
TXT, WIDE, TXT2, VAR = '??_C@_00CNPNBAHC@?$AA@', '??_C@_11LOCGONAA@?$AA?$AA@', '??_C@_01EEMJAFIK@?6?$AA@', '?NullChar@CCharString@@1DB'
STAND, OTHER, LEAF, F = '?g_szEmpty@@3QBDB', '?Other@@3HA', '??0CThing@@QAE@XZ', '?f@@YAXXZ'; AT, AV, AO = '00402008', '00403010', '00403020'
def fn(a=bytes(4), b=bytes(4), c=bytes(4)): return b'\x68' + a + b'\xb8' + b + b'\xb9' + c + b'\xe8\0\0\0\0\xc3'   # push text ; mov eax,text ; mov ecx,x ; call f
def image(a=AT, b=AV, c=AO, name='t.exe'): return exe(code=fn(V(a), V(b), V(c)), name=name)
def obj(first=TXT, second=TXT, third=OTHER, typ=6, field=bytes(4), own=(), pre=b'', call=F, at=6, more=()):
    """(sections, symbols): the row's function with the three data places; own: names the object defines itself, the texts always"""
    k = len(pre); s = [dict(name='.text', ch=TEXT, raw=pre + fn(b=field), rel=sorted([(k + 1, first, 6), (k + at, second, typ), (k + 11, third, 6), (k + 16, call, 20)] + [(k + o, x, t) for o, x, t in more]), sel=1)]
    y = ([('?before@@YAXXZ', 1, 0, 2, 0x20)] if pre else []) + [(LEAF, 1, k, 2, 0x20), (call, 0, 0, 2, 0x20)]
    for x in sorted({first, second, third, TXT, VAR, STAND, OTHER, WIDE, TXT2} | {x for _, x, _ in more}):
        if (x.startswith('??_C@') and x != 'x') or x in own: s.append(dict(name='.rdata', ch=0x40301040, raw=b'\0\0', rel=[], sel=2)); y.append((x, len(s), 0, 2, 0))
        else: y.append((x, 0, 0, 2, 0))
    return s, y
NEW = dict(second=VAR); LINE = (ROW, '6', TXT, VAR); LOG = 'LEAFEQ_TEXT_SITE %s +0x6: %s -> %s, Fable.exe %s' % (ROW, TXT, VAR, AV)
BIND = ((VAR, AV), (STAND, AV), (OTHER, AO), ('?Two@@3HA', AV), ('?Two@@3HA', AO))
def kit(*lines, h='\t'.join(TS.HEAD), rows=(ROW,)):
    d = tempfile.mkdtemp(dir=TMP); open(d + '/TEXT_SITE.tsv', 'w').write('\n'.join([h] + ['\t'.join(l) for l in lines]) + '\n'); open(d + '/rows.txt', 'w').write('\n'.join(rows) + '\n'); return d
def tab(name, L, h='symbol\ttarget\taddress'):
    p = os.path.join(TMP, name); open(p, 'w').write(h + '\n' + ''.join('\t'.join(x) + '\n' for x in L)); return p
def pdb(*names, demangles='1'):
    d = tempfile.mkdtemp(dir=TMP); open(d + '/egod_carved_names.tsv', 'w').write('# Ego_d\n' + ''.join('%s\tPUB32\t%s\n' % (n, demangles) for n in names)); open(d + '/egor_pdb_names.tsv', 'w').write('00401000\t_x\n'); return d
class Case(unittest.TestCase):
    def go(self, d=None, h=None, n=None, x=None, b=BIND, b2=None, names=((AV, VAR),), p=None, opts=(), m=(), row=ROW):
        o = coff('th.obj', *(h or obj())), coff('tn.obj', *(n or obj(**NEW)))
        r = subprocess.run([sys.executable, os.path.join(KT, 'leafeq.py')] + list(opts) + ['--text-site', d or kit(LINE), row, x or image(), tab('bh', b), tab('bn', b if b2 is None else b2), tab('nm', names, 'address\tsymbol'), p or pdb(VAR), *o, LEAF, LEAF, mapfile('tm', m)], capture_output=True, text=True)
        return r.returncode, r.stdout + r.stderr
    def passes(self, r, log=LOG): self.assertEqual(r[0], 0, r[1]); self.assertIn(log + '\n', r[1]); self.assertTrue(r[1].splitlines()[-1].startswith('LEAFEQ PASS ('))
    def refused(self, r, why): self.assertEqual(r[0], 1, r[1]); self.assertIn(why, r[1]); self.assertNotIn('LEAFEQ_TEXT_SITE', r[1]); self.assertNotIn('LEAFEQ PASS', r[1])
class Accept(Case):
    def test_accepted(self): self.passes(self.go()); self.passes(self.go(d=kit(LINE[:1] + ('0x6',) + LINE[2:]), opts=('--retail-addr', ROW)))
    def test_needed(self):   # without the option, with a file that names another row, with a map line for the place or for the text everywhere
        o = coff('th.obj', *obj()), coff('tn.obj', *obj(**NEW)); q = lambda *m: subprocess.run([sys.executable, os.path.join(KT, 'leafeq.py'), *o, LEAF, LEAF, tab('tm3', m, 'old\tnew')], capture_output=True, text=True)
        self.assertEqual(q().returncode, 1); self.assertEqual(q((TXT, VAR)).returncode, 1); r = q((TXT, VAR, '6')); self.assertEqual(r.returncode, 1); self.assertIn('for __real@ constants only', r.stderr)
        self.refused(self.go(d=kit(('00401020',) + LINE[1:])), 'relocations differ')
    def test_beside_other_changes(self):   # everything else is compared as always
        n = obj(call='?g@@YAXXZ', **NEW); self.passes(self.go(n=n, m=((F, '?g@@YAXXZ'),))); self.refused(self.go(n=n), 'relocations differ'); self.refused(self.go(n=obj(third='?Two@@3HA', **NEW)), 'relocations differ')
        n = obj(**NEW); n[0][0]['raw'] = b'\x6a' + n[0][0]['raw'][1:]; self.refused(self.go(n=n), 'bytes differ')
    def test_behind_another_function(self):
        p = b'\x33\xc0\xc3'; self.passes(self.go(h=obj(pre=p), n=obj(pre=p, **NEW)))
        for off in ('12', '40'): self.refused(self.go(d=kit(LINE[:1] + (off,) + LINE[2:]), h=obj(pre=p), n=obj(pre=p, **NEW)), 'outside the row\'s function')
    def test_1_head(self):
        self.refused(self.go(h=obj(second=TXT2)), '1: HEAD has not one DIR32 to %s there' % TXT); self.refused(self.go(h=obj(second=WIDE)), '1: HEAD has not one'); self.refused(self.go(d=kit((ROW, '6', WIDE, VAR))), '1: HEAD has not one DIR32 to %s there' % WIDE)
        self.refused(self.go(h=obj(typ=7)), '1: HEAD has not one DIR32'); self.refused(self.go(h=obj(field=b'\1\0\0\0')), '1: the field of HEAD holds an addend'); self.refused(self.go(h=obj(second=STAND), d=kit((ROW, '6', STAND, VAR))), 'is no text constant')
        for off in ('5', '7', '10'): self.refused(self.go(d=kit((ROW, off, TXT, VAR))), '1: HEAD has not one')   # a stale offset
        h = obj(); h[1][[y[0] for y in h[1]].index(TXT)] = (TXT, 0, 0, 2, 0); self.refused(self.go(h=h), '1: HEAD\'s object does not define')
    def test_2_new(self):
        self.refused(self.go(n=obj()), '2: the new object has not one DIR32'); self.refused(self.go(n=obj(second=STAND)), '2: the new object has not one DIR32'); self.refused(self.go(n=obj(typ=7, **NEW)), '2: the new object has not one DIR32')
        self.refused(self.go(n=obj(field=b'\1\0\0\0', **NEW)), '2: the field of the new object holds an addend')
    def test_2_both_places(self):   # the text that has to stay goes too: not listed, then listed
        n = obj(first=VAR, second=VAR); self.refused(self.go(n=n), 'relocations differ'); self.refused(self.go(n=n, d=kit(LINE, (ROW, '1', TXT, VAR))), '+0x1: 5: Fable.exe holds %s there' % AT)
    def test_the_wrong_place(self): self.refused(self.go(n=obj(first=VAR), d=kit((ROW, '1', TXT, VAR))), '5: Fable.exe holds %s there' % AT)
    def test_3_a_text_for_a_text(self):   # also with a binding, a name and a PDB line for the new text
        k = kit((ROW, '6', TXT, TXT2)); self.refused(self.go(d=k, n=obj(second=TXT2), b=BIND + ((TXT2, AV),), names=((AV, TXT2),), p=pdb(TXT2)), '3: %s is a constant' % TXT2)
        self.refused(self.go(n=obj(own=(VAR,), **NEW)), '3: %s is no undefined external' % VAR); n = obj(**NEW); i = [y[0] for y in n[1]].index(VAR); n[1][i] = (VAR, 0, 4, 2, 0); self.refused(self.go(n=n), 'no undefined external')
    def test_4_binding(self):
        no = tuple(x for x in BIND if x[0] != VAR); self.refused(self.go(b=no), '4: %s stands for no address at HEAD' % VAR); self.refused(self.go(b=no, b2=BIND), '4: %s stands for no address at HEAD' % VAR)   # only the kit adds it
        self.refused(self.go(b2=no), '4: %s stands for no address after the kit' % VAR); self.refused(self.go(b=BIND + ((VAR, AO),)), 'not for one address'); self.refused(self.go(b2=BIND + ((VAR, AO),)), 'after the kit'); self.refused(self.go(b2=no + ((VAR, AO),)), 'after the kit')
    def test_5_the_exe(self):
        self.refused(self.go(b=((VAR, AO),), names=((AO, VAR),)), '5: Fable.exe holds %s there' % AV); self.refused(self.go(x=image(b=AT, name='u.exe')), '5: Fable.exe holds %s there' % AT); self.refused(self.go(x=os.path.join(TMP, 'none.exe')), '5: Fable.exe holds nothing there')
    def test_6_a_stand_in(self):   # it is bound to the same address; only the name list and the PDB tell
        k, n = kit((ROW, '6', TXT, STAND)), obj(second=STAND); self.refused(self.go(d=k, n=n), '6: NAMES.tsv has %s for %s, not %s' % (VAR, AV, STAND)); self.refused(self.go(d=k, n=n, names=((AV, STAND),)), '6: no PDB name set has ' + STAND)
        self.refused(self.go(names=()), '6: NAMES.tsv has no name'); self.refused(self.go(names=((AV, VAR), (AV, STAND))), '6: NAMES.tsv has'); self.refused(self.go(p=pdb(OTHER)), '6: no PDB'); self.refused(self.go(p=pdb(VAR, demangles='0')), '6: no PDB'); self.refused(self.go(p=TMP + '/none'), '6: no PDB')
    def test_7_the_other_places(self):
        self.refused(self.go(h=obj(first=TXT2), n=obj(first=TXT2, **NEW)), '7: the other places of the text have to stand for one other address in Fable.exe: there is none')
        self.refused(self.go(x=image(a=AV, name='u.exe')), '7: '); self.refused(self.go(x=image(c=AO, name='u.exe'), h=obj(third=TXT), n=obj(third=TXT, **NEW)), '7: '); self.passes(self.go(x=image(c=AT, name='u.exe'), h=obj(third=TXT), n=obj(third=TXT, **NEW)))
    def test_8_the_file(self):
        self.refused(self.go(d=kit(LINE, LINE)), 'two lines for one place'); self.refused(self.go(d=kit(LINE, (ROW, '8', TXT, VAR))), 'two lines for one place'); self.refused(self.go(d=kit(LINE[:3])), 'not a line of'); self.refused(self.go(d=kit(LINE, h='x')), 'the header is not')
        for l in (('0x8D7C20', '6', TXT, VAR), (ROW, 'x', TXT, VAR), (ROW, '6', '', VAR), (ROW, '6', TXT, 'a b')): self.refused(self.go(d=kit(l)), 'not a line of')
    def test_never_with_eh(self): r = self.go(opts=('--eh', '--funclet', '0x8')); self.assertNotEqual(r[0], 0); self.assertNotIn('LEAFEQ PASS', r[1]); self.assertNotIn('LEAFEQ_TEXT_SITE', r[1])
class Gate(unittest.TestCase):
    def main(self, *a):
        b = io.StringIO()
        with contextlib.redirect_stdout(b), contextlib.redirect_stderr(io.StringIO()): return TS.main(list(a)), b.getvalue().strip()
    def test_options(self):
        d = kit(LINE); o = ('x', 'h', 'n', 'm', 'p'); self.assertEqual(self.main('options', d, ROW, *o, ''), (0, ' '.join(('--text-site', d, ROW) + o))); self.assertEqual(self.main('options', d, '00401020', *o, ''), (0, '')); self.assertEqual(self.main('options', TMP, ROW, *o), (0, ''))
        r = self.main('options', d, ROW, *o, '--eh --funclet 0x8'); self.assertEqual(r[0], 1); self.assertIn('an EH funclet row', r[1]); self.assertEqual(self.main('options', kit(LINE[:2]), '00401020', *o)[0], 1)
        for a in ((), ('options', d), ('grade', 'MATCH'), ('used', d)): self.assertEqual(self.main(*a)[0], 2)
    def test_grade(self):
        for h, n, w in (('RELOCATION_MATCH', 'RELOCATION_MATCH', 0), ('MATCH', 'RELOCATION_MATCH', 1), ('RELOCATION_MATCH', 'MATCH', 1), ('none', 'RELOCATION_MATCH', 1), ('RELOCATION_MATCH', 'none', 1), ('MATCH', 'MATCH', 1)): self.assertEqual(self.main('grade', h, n)[0], w, (h, n))
    def used(self, d, log=LOG, last='LEAFEQ PASS (21 bytes)'):
        l = tempfile.mkdtemp(dir=TMP)
        if log is not None: open(l + '/LEAFEQ_%s.txt' % ROW, 'w').write(log + '\n' + last + '\n')
        return self.main('used', d, l)
    def test_every_line_used(self):
        self.assertEqual(self.used(kit(LINE)), (0, 'TEXT_SITE.tsv: 1 of 1 lines used'))
        for r in (self.used(kit(LINE), None), self.used(kit(LINE), last='LEAFEQ FAIL (x)'), self.used(kit(LINE), LOG + 'x'), self.used(kit(LINE), LOG.replace(VAR, STAND)), self.used(kit(LINE, (ROW, '1', TXT, VAR)))): self.assertEqual(r[0], 1); self.assertIn('the line was not used', r[1])
        r = self.used(kit(LINE, rows=('00401020',))); self.assertEqual(r[0], 1); self.assertIn('is no row of the kit', r[1])
    def test_land_check(self):
        t = open(os.path.join(KT, 'land_check.sh'), encoding='utf-8').read(); g = t[t.index('\nstep 7d\n'):t.index('\nstep 7b\n')]; self.assertIn(' text_site.py ', t[:t.index('\nstep 0\n')]); i = g.index
        self.assertLess(i('$KT/text_site.py options $NR $a $L/own_leq/exe $L/reloc_bindings_head.tsv rebuild/oracles/reloc_bindings.tsv $L/own_leq/names_head.tsv ghidra_out "$EH"'), i('LEQ="$LEQ $TS"')); self.assertLess(i('LEQ="$LEQ $TS"'), i('$KT/leafeq.py $LEQ ')); self.assertLess(i('$KT/leafeq.py $LEQ '), i('$KT/text_site.py grade '))
        self.assertIn('|| stop "leafeq $a: $TS"', g); self.assertIn('git show HEAD:rebuild/candidates/manual/naming/status/NAMES.tsv > $L/own_leq/names_head.tsv', g); self.assertRegex(g, r'text_site\.py grade "\$\{hg:-none\}" "\$\{ng:-none\}" \|\| stop ')
        self.assertTrue(re.search(r'^if \[ -f \$NR/TEXT_SITE\.tsv \]; then python3 \$KT/text_site\.py used \$NR \$L .*stop "TEXT_SITE\.tsv"', g[i('done < $L/own_leq/plan.tsv'):], re.M))   # also when the kit has no LEAFEQ.tsv line at all
    def test_builder(self):
        t = open(RB.__file__, encoding='utf-8').read(); self.assertIn('TEXT_SITE.tsv', RB.AUTHOR_FILES); self.assertIn("topt, why = TSI.options(td, o, ", t); self.assertIn("nopt = nopt + topt", t); self.assertIn("'number_symbol.py', 'text_site.py',", t); self.assertLess(t.index('lost = sorted(tsi - set(ok))'), t.index('    assemble(a, ent, L, ok'))
if __name__ == '__main__': unittest.main(warnings='ignore')
