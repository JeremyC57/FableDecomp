#!/usr/bin/env python3
"""test_harmless_copy.py [-v] : kit/harmless_copy.py, the one rule for a gained copy that does the same as its home, and its two callers.
  test_harmless_copy.py              unit tests on small COFF objects made here; no compiler, no Fable.exe
  test_harmless_copy.py --mutants    each condition of the module is broken once; the unit tests must notice every one
  HARMLESS_REAL=FILE                 also the real objects: lines `name <tab> expect <tab> kit <tab> row <tab> leaf <tab> home <tab> symbol <tab> object <tab> home object`,
                                     expect = OK or the start of the refusal (needs FABLE_ROOT, FABLE_EXE and the lane environment)"""
import os, re, shutil, struct, subprocess, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(os.path.dirname(HERE)); sys.dont_write_bytecode = True
MOD = os.environ.get('HARMLESS_MODULE') or os.path.join(HERE, 'harmless_copy.py')
import importlib.util
_s = importlib.util.spec_from_file_location('harmless_copy', MOD); H = importlib.util.module_from_spec(_s); _s.loader.exec_module(H); H.LT = LT
TMP = tempfile.mkdtemp(prefix='harmless_test_'); ROW, HOME, THIN, OTHER = '00500000', '00400000', '00700000', '00600000'; SYM = '?copy@C@@QAEXXZ'; LEAF = '?row@C@@QAEXXZ'

def obj(name, S):
    """i386 COFF. S: dict(sec, sym, raw, rel=[symbol], cls=2, sel=2 or None for no COMDAT, asc=section number, code=True)"""
    syms = []; st = bytearray(4); ix = {}
    def nm(s):
        b = s.encode('latin1')
        if len(b) <= 8: return b.ljust(8, b'\0')
        o = len(st); st.extend(b + b'\0'); return struct.pack('<II', 0, o)
    n = lambda: sum(len(x) // 18 for x in syms)
    for i, s in enumerate(S, 1):
        sel = 5 if s.get('asc') else s.get('sel', 2); syms.append(nm(s['sec']) + struct.pack('<IhHBB', 0, i, 0, 3, 1) + struct.pack('<IHHIHBB', len(s['raw']), 0, 0, 0, s.get('asc') or 0, sel or 0, 0).ljust(18, b'\0'))
        if s.get('sym'): ix[s['sym']] = n(); syms.append(nm(s['sym']) + struct.pack('<IhHBB', 0, i, 0x20 if s.get('code', True) else 0, s.get('cls', 2), 0))
    for s in S:
        for r in s.get('rel', []):
            if r not in ix: ix[r] = n(); syms.append(nm(r) + struct.pack('<IhHBB', 0, 0, 0x20, 2, 0))
    ro = 20 + 40 * len(S); lo = ro + sum(len(s['raw']) for s in S); hd = body = rl = b''
    for s in S:
        rel = b''.join(struct.pack('<IIH', 4 * k, ix[r], 20) for k, r in enumerate(s.get('rel', []))); ch = (0x20 if s.get('code', True) else 0x40) | (0x1000 if s.get('asc') or s.get('sel', 2) else 0)
        hd += s['sec'].encode().ljust(8, b'\0') + struct.pack('<IIIIIIHHI', 0, 0, len(s['raw']), ro + len(body), lo + len(rl) if rel else 0, 0, len(s.get('rel', [])), 0, ch); body += s['raw']; rl += rel
    st[:4] = struct.pack('<I', len(st)); p = os.path.join(TMP, name)
    open(p, 'wb').write(struct.pack('<HHIIIHH', 0x14c, len(S), 0, lo + len(rl), n(), 0, 0) + hd + body + rl + b''.join(syms) + bytes(st)); return p
def unit(name, raw=b'\x56' * 24, helper=b'\x90' * 8, ext='??3@YAXPAX@Z', hname='?help@@YAXXZ', used=True, vt=False, sel=2, priv='$SG10', text=b'text', more=()):
    """a row's object: the row, the copy, a helper only the copy calls, a private text, the copy's debug record"""
    S = [dict(sec='.text', sym=LEAF, raw=b'\xc3' * 8, rel=[SYM] if used else [], sel=None), dict(sec='.text', sym=SYM, raw=raw, rel=[ext, hname, priv], sel=sel),
         dict(sec='.text', sym=hname, raw=helper), dict(sec='.rdata', sym=priv, raw=text, cls=3, code=False, sel=None), dict(sec='.debug$F', raw=b'\0' * 8, rel=[SYM], asc=2, code=False)]
    if vt: S.append(dict(sec='.rdata', sym='??_7C@@6B@', raw=b'\0' * 8, code=False))
    return obj(name, S + list(more))
PK = '# leaf %s  source_a=yes  \nNEQ\tNEQ\t%s\tb,c\tpickany\t24\t20\ty\ty\t%s\n' % (LEAF, HOME, SYM)

class Base(unittest.TestCase):
    def setUp(s):
        s.d = tempfile.mkdtemp(dir=TMP); s.root = os.path.join(s.d, 'root'); s.kit = os.path.join(s.d, 'kit'); os.makedirs(s.kit); o = os.path.join(s.root, 'rebuild/oracles'); os.makedirs(o)
        os.makedirs(os.path.join(s.root, 'rebuild/src/compiled')); s.cat([(ROW, 'row.cpp', 'int row;\n'), (HOME, 'home.cpp', 'int home;\n'), (OTHER, 'other.cpp', 'int other;\n'), (THIN, 'thin.cpp', '// thin\n#include "../src/compiled/f_00500000.cpp"\n')])
        s.order([HOME, OTHER, ROW]); s.w(s.root, 'rebuild/oracles/link_order_first.tsv', 'row_object\tmust_stand_before\tf\tb\tu\n'); s.w(s.root, 'rebuild/oracles/link_order_startup.txt', ''); s.w(s.root, 'rebuild/oracles/link_order_rings.tsv', 'a\tb\n')
        s.o = unit('row.obj'); s.h = unit('home.obj', raw=b'\x57' * 20); s.sha = H.copy_hash(H.Obj(s.o), 2); s.ref(); s.ok(); s.w(s.kit, 'README.md', '# Kit\n- Cures tried for 0x%s 0x%s: declaration only, the row does not match.\n' % (ROW, HOME))
        s.pk = PK; s.leaf = lambda *a: True; s.vt = 'GATE2 OK'
    def w(s, d, f, t): open(os.path.join(d, f), 'w', encoding='utf-8').write(t)
    def cat(s, L):
        L = [(a, 'f_%s.cpp' % a, t) for a, _, t in L]
        s.w(s.root, 'rebuild/build_candidates.ps1', ''.join("    [pscustomobject]@{\n        Address = '%s'\n        Source = '%s'\n    }\n" % x[:2] for x in L))
        for a, f, t in L: s.w(s.root, 'rebuild/src/compiled/' + f, t)
    def order(s, L): s.w(s.root, 'rebuild/oracles/link_order.txt', '\n'.join(L) + '\n')
    def ref(s, *L): s.w(s.kit, 'DIFFCOPY_REF.tsv', 'home\trow\tsymbol\treason\n' + ''.join('\t'.join(x) + '\n' for x in (L or [(HOME, ROW, SYM, 'does the same')])))
    def line(s, runs=60, bl='3/3 4/4', mi='7 / 8', no=' Not found, and why it changes nothing: +e mov dword ptr [esi + 4], eax: zero first, written again.', same='Same behaviour: ', sha=None, home=HOME, row=ROW, sym=SYM):
        return '- home 0x%s %s (retail 20 bytes); copy in 0x%s (in the kit), 24 bytes. %s%s runs, blocks run in home and copy %s, mistakes found %s. Copy sha1 %s.%s\n' % (home, sym, row, same, runs, bl, mi, sha or s.sha, no)
    def ok(s, *L, **k): s.w(s.kit, 'DIFFCOPY_OK.txt', 'text\n\n' + ''.join(L or [s.line(**k)]))
    def run_(s, row=ROW, home=HOME):
        a, b, c = H.leaf_ok, H.pk_all, H.tables; H.leaf_ok, H.pk_all, H.tables = (lambda root, o, r, t, sym=None: s.leaf(r)), (lambda *x: ''), (lambda *x: s.vt)
        try: return H.check(s.kit, row, home, SYM, s.o, s.pk, s.h, s.root)
        finally: H.leaf_ok, H.pk_all, H.tables = a, b, c
    def no(s, want, **k):
        r = s.run_(**k); s.assertTrue(r.startswith(want), 'want %r, got %r' % (want, r)); return r

class Accepted(Base):
    def test_all_conditions(s): s.assertEqual(s.run_(), '')
    def test_no_missed_mistake(s): s.ok(mi='8 / 8', no=''); s.assertEqual(s.run_(), '')
    def test_two_reasons_one_with_semicolon(s): s.ok(mi='6 / 8', no=' Not found, and why it changes nothing: +4 lea ecx, [esp + 8]: a tag object; never read; +e mov eax, 1: written again later.'); s.assertEqual(s.run_(), '')
    def test_class_table_ok(s): s.o = unit('vt.obj', vt=True); s.assertEqual(s.run_(), '')

class A_files(Base):
    def test_ref_missing(s): s.ref((HOME, OTHER, SYM, 'x')); s.no('a)')
    def test_ref_other_symbol(s): s.ref((HOME, ROW, SYM + 'x', 'x')); s.no('a)')
    def test_ref_twice(s): s.ref((HOME, ROW, SYM, 'x'), (HOME, ROW, SYM, 'y')); s.no('a)')
    def test_ref_no_reason(s): s.ref((HOME, ROW, SYM, ' ')); s.no('a)')
    def test_ref_no_header(s): s.w(s.kit, 'DIFFCOPY_REF.tsv', '\t'.join((HOME, ROW, SYM, 'r')) + '\n'); s.no('a)')
    def test_ref_other_columns(s): s.w(s.kit, 'DIFFCOPY_REF.tsv', 'row\thome\tsymbol\treason\n' + '\t'.join((HOME, ROW, SYM, 'r')) + '\n'); s.no('a)')
    def test_only_in_ref(s): os.remove(os.path.join(s.kit, 'DIFFCOPY_OK.txt')); s.no('a) no DIFFCOPY_OK')
    def test_only_in_ok(s): os.remove(os.path.join(s.kit, 'DIFFCOPY_REF.tsv')); s.no('a) DIFFCOPY_REF')
    def test_proof_of_another_pair(s): s.ok(row=OTHER); s.no('a) DIFFCOPY_OK.txt has 0')
    def test_proof_twice(s): s.ok(s.line(), s.line()); s.no('a) DIFFCOPY_OK.txt has 2')
    def test_not_same(s): s.ok(same='Not decided: '); s.no('a) the proof line')
    def test_no_numbers(s): s.ok('- home 0x%s %s (x); copy in 0x%s (y). Same behaviour, shown.\n' % (HOME, SYM, ROW)); s.no('a) the proof line')
    def test_no_hash(s): s.ok(s.line().replace(' Copy sha1 ' + s.sha + '.', '')); s.no('a) the proof line')
    def test_home_block_missing(s): s.ok(bl='2/3 4/4'); s.no('a) not every block')
    def test_copy_block_missing(s): s.ok(bl='3/3 3/4'); s.no('a) not every block')
    def test_no_blocks(s): s.ok(bl='0/0 4/4'); s.no('a) the proof has no runs')
    def test_no_runs(s): s.ok(runs=0); s.no('a) the proof has no runs')
    def test_no_mistakes_tried(s): s.ok(mi='0 / 0', no=''); s.no('a) the control')
    def test_unexplained(s): s.ok(no=''); s.no('a) 1 mistakes')
    def test_one_of_two_explained(s): s.ok(mi='6 / 8'); s.no('a) 2 mistakes')
    def test_same_place_twice(s): s.ok(mi='6 / 8', no=' Not found, and why it changes nothing: +e mov eax, 1: written again; +e mov eax, 1: written again.'); s.no('a) 2 mistakes')
    def test_empty_reason(s): s.ok(no=' Not found, and why it changes nothing: +e mov eax, 1: -.'); s.no('a) 1 mistakes')
    def test_place_outside(s): s.ok(no=' Not found, and why it changes nothing: +18 mov eax, 1: written again later.'); s.no('a) a place')

class B_row(Base):
    def test_own_function(s): s.leaf = lambda r: r != ROW; s.no('b)')
    def test_class_table(s): s.o = unit('vt2.obj', vt=True); s.vt = 'GATE2 FAIL 1'; s.no('b) class tables')

class C_order(Base):
    def test_strong_copy(s): s.o = unit('strong.obj', sel=1); s.no('c) the copy: the definition is not pick-any')
    def test_plain_copy(s): s.o = unit('plain.obj', sel=None); s.no('c) the copy: the definition is not pick-any')
    def test_pk_says_strong(s): s.pk = PK.replace('pickany', 'strong'); s.no('c) pk_all')
    def test_home_later(s): s.order([ROW, OTHER, HOME]); r = s.no('c) home'); s.assertIn('An order exists', r); s.assertIn('%s\t%s\t%s\tsame' % (HOME, ROW, SYM), r)
    def test_ring(s): s.order([ROW, OTHER, HOME]); s.w(s.root, 'rebuild/oracles/link_order_first.tsv', 'x\ty\n%s\t%s\n' % (ROW, HOME)); s.assertIn('No order can be made', s.no('c) home'))
    def test_known_ring(s): s.order([ROW, OTHER, HOME]); s.w(s.root, 'rebuild/oracles/link_order_rings.tsv', 'x\ty\n%s\t%s\n' % (HOME, ROW)); s.assertIn('link_order_rings', s.no('c) home'))
    def test_row_missing(s): s.order([HOME, OTHER]); s.assertIn('no thin row', s.no('c) 0x' + ROW))
    def test_source_missing(s): s.order([HOME, OTHER]); os.remove(os.path.join(s.root, 'rebuild/src/compiled/f_00500000.cpp')); s.no('c) 0x' + ROW)
    def test_home_missing(s): s.order([OTHER, ROW]); s.no('c) 0x' + HOME)
    def test_file_missing(s): os.remove(os.path.join(s.root, 'rebuild/oracles/link_order.txt')); s.no('c) no rebuild/oracles/link_order.txt')
    def thin(s, L): s.order(L); s.ref((HOME, THIN, SYM, 'r')); s.ok(row=THIN); s.w(s.kit, 'README.md', 'Cures tried for 0x%s 0x%s: declaration only, no match.\n' % (THIN, HOME))
    def test_thin_row(s): s.thin([HOME, OTHER, ROW]); s.assertEqual(s.run_(row=THIN), '')
    def test_thin_row_two_steps(s):
        s.cat([(ROW, 'row.cpp', '#include "../src/compiled/f_00600000.cpp"\n'), (HOME, 'home.cpp', 'int h;\n'), (OTHER, 'other.cpp', 'int o;\n'), (THIN, 'thin.cpp', '#include "../src/compiled/f_00500000.cpp"\n')]); s.thin([HOME, OTHER]); s.assertEqual(s.run_(row=THIN), '')
    def test_thin_row_source_before_home(s): s.thin([ROW, OTHER, HOME]); s.assertIn('thin row of 0x' + ROW, s.no('c) home', row=THIN))
    def test_thin_row_source_missing(s): s.thin([HOME, OTHER]); s.assertIn('no thin row of a row that has one', s.no('c) 0x' + THIN, row=THIN))
    def test_thin_row_with_a_comment(s): s.w(s.root, 'rebuild/src/compiled/f_00700000.cpp', '/* a\n b */\n#include "../src/compiled/f_00500000.cpp"   // the parent\n'); s.thin([HOME, OTHER, ROW]); s.assertEqual(s.run_(row=THIN), '')
    def test_line_of_its_own_wins(s): s.thin([ROW, OTHER, HOME, THIN]); s.assertEqual(s.run_(row=THIN), '')
    def test_include_with_code_is_not_thin(s):
        s.w(s.root, 'rebuild/src/compiled/f_00700000.cpp', '#include "../src/compiled/f_00500000.cpp"\nint more;\n'); s.thin([HOME, OTHER, ROW]); s.assertIn('no thin row', s.no('c) 0x' + THIN, row=THIN))
    def test_home_in_the_same_object(s):
        s.cat([(ROW, 'row.cpp', 'int r;\n'), (HOME, 'home.cpp', '#include "../src/compiled/f_00500000.cpp"\n')]); s.order([ROW]); s.assertIn('one object', s.no('c) home'))

class D_hash(Base):
    def other(s, **k): s.o = unit('other.obj', **k); s.no('d)')
    def test_bytes(s): s.other(raw=b'\x56' * 23 + b'\x57')
    def test_callee(s): s.other(ext='_free')
    def test_helper_body(s): s.other(helper=b'\x91' * 8)
    def test_text_behind_a_private_name(s): s.other(text=b'texu')
    def test_private_number(s): s.o = unit('priv.obj', priv='$SG9999'); s.assertEqual(s.run_(), '')
    def test_anonymous_namespace(s):
        a, b, c = (H.copy_hash(H.Obj(unit('n.obj', ext=x)), 2) for x in ('?f@?A0x12345678@@YAXXZ', '?f@?A0xabcdef01@@YAXXZ', '?g@?A0xabcdef01@@YAXXZ')); s.assertEqual(a, b); s.assertNotEqual(a, c)

class E_stops(Base):
    def test_strong_home(s): s.h = unit('hs.obj', sel=1); s.no('e) the home: the definition is not pick-any')
    def test_home_without_the_name(s): s.h = obj('hn.obj', [dict(sec='.text', sym='?other@@YAXXZ', raw=b'\xc3')]); s.no('e) the home: 0 definitions')
    def test_home_object_missing(s): s.h = os.path.join(TMP, 'nothing.obj'); s.no('e) no object of the home')
    def test_home_not_retail(s): s.leaf = lambda r: r != HOME; s.no('e) the home row')
    def test_home_no_catalog_row(s): s.cat([(ROW, 'row.cpp', 'int r;\n')]); s.assertIn('no catalog row', s.no('c) the home'))
    def test_ambiguous(s): s.pk = PK.replace('NEQ\tNEQ', 'NEQ_AMBIG\tNEQ'); s.no('e) pk_all')
    def test_other_address(s): s.pk = PK.replace(HOME, OTHER); s.no('e) pk_all')
    def test_two_lines(s): s.pk = PK + PK.splitlines()[1].replace(HOME, OTHER) + '\n'; s.no('e) pk_all')
    def test_no_address(s): s.pk = PK.replace('NEQ\tNEQ\t' + HOME, 'NOADDR\tNOADDR\t-'); s.no('e) pk_all')
    def test_nothing_refers_to_it(s): s.o = unit('un.obj', used=False); s.sha = H.copy_hash(H.Obj(s.o), 2); s.ok(); s.no('e) nothing refers')
    def test_only_records_refer_to_it(s):
        for m in (dict(sec='.debug$S', raw=b'\0' * 8, rel=[SYM], code=False, sel=None), dict(sec='.xdata$x', raw=b'\0' * 8, rel=[SYM], code=False, asc=2)):
            s.o = unit('rec.obj', used=False, more=[m]); s.sha = H.copy_hash(H.Obj(s.o), 2); s.ok(); s.no('e) nothing refers')
    def test_data_refers_to_it(s): s.o = unit('dat.obj', used=False, more=[dict(sec='.rdata', sym='?t@@3PAXA', raw=b'\0' * 4, rel=[SYM], code=False)]); s.assertEqual(s.run_(), '')
    def test_no_cures(s): s.w(s.kit, 'README.md', '# Kit\n'); s.no('e) the README')
    def test_cures_of_another_home(s): s.w(s.kit, 'README.md', 'Cures tried for 0x%s 0x%s: declaration only, no match\n' % (ROW, OTHER)); s.no('e) the README')
    def test_cures_empty(s): s.w(s.kit, 'README.md', 'Cures tried for 0x%s 0x%s: -\n' % (ROW, HOME)); s.no('e) the README')

class Callers(unittest.TestCase):
    """the builder and step 5 call this module and count what passed; step 5's shell function keeps every refused and every unnamed copy"""
    B = os.environ.get('HARMLESS_BUILDER') or os.path.join(LT, 'naming_batch/respell_batch.py'); G = os.environ.get('HARMLESS_GATE') or os.path.join(HERE, 'land_check.sh')
    def test_one_rule(s):
        b = open(s.B, encoding='utf-8').read(); g = open(s.G, encoding='utf-8').read()
        s.assertEqual(b.count('HARM.check('), 1); s.assertIn("print('harmless copies accepted: %d'", b); s.assertEqual(g.count('harmless_copy.py check'), 1); s.assertEqual(len(re.findall(r'pkdebt \$a \$o;.{0,150}?harmless \$a \$o;', g, re.S)), 2)
        s.assertIn('harmless copies accepted: $(cat $L/HARMLESS_used.txt', g); s.assertNotIn('Same behaviour', b + g)
    def test_step5_function(s):
        g = open(s.G, encoding='utf-8').read(); f = re.search(r'^harmless\(\) \{.*?^    else .*?\}\n', g, re.M | re.S)[0]; d = tempfile.mkdtemp(dir=TMP)
        for x in ('kt', 'nr', 'L/pk', 'L/lv/00/40/' + HOME): os.makedirs(os.path.join(d, x))
        open(d + '/kt/harmless_copy.py', 'w').write("import sys\na=sys.argv\nif a[1]=='named': sys.exit(a[5]=='?unnamed')\nprint('line',a[5]); sys.exit(a[5]!='?good')\n"); open(d + '/nr/DIFFCOPY_REF.tsv', 'w').write('x\n'); open(d + '/L/lv/00/40/%s/%s.obj' % (HOME, HOME), 'w').close()
        open(d + '/L/pk/gained_%s.tsv' % ROW, 'w').write(''.join('%s\t%s\n' % (HOME, x) for x in ('?good', '?bad', '?unnamed')))
        r = subprocess.run(['bash', '-c', 'set -u -o pipefail; KT=%s/kt NR=%s/nr L=%s/L LT=x; plan() { :; }\n%s\nharmless %s row.obj' % (d, d, d, f, ROW)], capture_output=True, text=True)
        s.assertEqual(open(d + '/L/pk/gained_%s.tsv' % ROW).read().split(), [HOME, '?bad', HOME, '?unnamed'], r.stderr); s.assertEqual(open(d + '/L/HARMLESS_used.txt').read(), 'line ?good\n'); s.assertEqual(open(d + '/L/HARMLESS_refused.txt').read(), 'line ?bad\n')
        os.remove(d + '/nr/DIFFCOPY_REF.tsv'); open(d + '/L/pk/gained_%s.tsv' % ROW, 'w').write('%s\t?good\n' % HOME)
        subprocess.run(['bash', '-c', 'set -u -o pipefail; KT=%s/kt NR=%s/nr L=%s/L LT=x; plan() { :; }\n%s\nharmless %s row.obj' % (d, d, d, f, ROW)]); s.assertIn('?good', open(d + '/L/pk/gained_%s.tsv' % ROW).read())

    def builder(s, refuse=(), proved=(ROW,), head=(), new=('?good', '?bad', '?unnamed', '?kept'), names=('?good', '?bad', '?kept')):
        """the builder's own lines, cut out of respell_batch.py, on given pk_all readings -> (gained after the block, accepted, reasons, kit folder or exit text)"""
        import collections, contextlib, glob, io, textwrap, types
        t = open(s.B, encoding='utf-8').read(); cut = lambda a, b: textwrap.dedent(t[t.index(a):t.index(b)]); d = tempfile.mkdtemp(dir=TMP); src = os.path.join(d, 'src'); out = os.path.join(d, 'out'); os.makedirs(src); os.makedirs(out)
        for f in ('DIFFCOPY_REF.tsv', 'DIFFCOPY_OK.txt'): open(os.path.join(src, f), 'w').write(f)
        open(os.path.join(src, 'README.md'), 'w').write('x\nCures tried for 0x1 0x2: a\n'); open(os.path.join(out, 'README.md'), 'w').write('# Kit\n')
        calls = []; HM = types.SimpleNamespace(named=lambda k, r, h, y: y in names, check=lambda k, r, h, y, *x: calls.append((y, x[2])) or ('b) no' if y in refuse else ''))
        a = types.SimpleNamespace(harmless=src, _harm=[(OTHER, '?x', HOME)], _pkwhy={}); q = lambda L: {(HOME, y) for y in L}
        e = dict(HARM=HM, harm_order=None, a=a, o=ROW, O=d, no='', nk='nk', hk='hk', neq=lambda x, m: q(new if x == 'nk' else head), gained=sorted(q(new) - q(head)), os=os, glob=glob, shutil=shutil, sys=sys, ROOT=d, ent={HOME: {'Source': 'x'}}, cc=lambda *x: True)
        exec(cut("        if HARM:   # --harmless", "        if gained:\n            a._pkdebt"), e); w = io.StringIO()
        e.update(ok=set(proved), L=[{'owner': HOME}, {'owner': ROW}], out=out, rd=os.path.join(out, 'README.md'))
        try:
            with contextlib.redirect_stdout(w): exec(cut("    harm = [d for d in getattr", "    # predicted moves:"), e); exec(cut("    if a.harmless:\n        cures", "    retc = [d for d in getattr(a, '_retc', []) if d[0] in ok]\n    for d"), e)
        except SystemExit as x: return e['gained'], a._harm, a._pkwhy, str(x), calls
        return e['gained'], a._harm, a._pkwhy, out, w.getvalue()
    def test_builder(s):
        g, h, w, out, txt = s.builder(refuse=('?bad',), proved=(ROW, HOME), head=('?kept',)); s.assertEqual([x[1] for x in g], ['?bad', '?unnamed']); s.assertEqual([x[1] for x in h], ['?x', '?good', '?kept'])
        s.assertEqual(w, {(ROW, '?bad'): 'refused as a harmless copy: b) no'}); s.assertIn('harmless copies accepted: 2\n', txt); s.assertEqual(sorted(os.listdir(out)), ['DIFFCOPY_OK.txt', 'DIFFCOPY_REF.tsv', 'README.md']); s.assertIn('Cures tried for 0x1 0x2: a', open(os.path.join(out, 'README.md')).read())
    def test_builder_kept_copy_refused(s): s.assertEqual([x[1] for x in s.builder(refuse=('?kept',), proved=(ROW, HOME), head=('?kept',), new=('?kept',))[0]], ['?kept'])
    def test_builder_kept_copy_not_named(s): g, h = s.builder(proved=(ROW, HOME), head=('?old',), new=('?old',))[:2]; s.assertEqual((g, len(h)), ([], 1))
    def test_builder_home_did_not_prove(s): s.assertIn('the home did not prove', s.builder(new=('?good',))[3])
    def test_builder_row_did_not_prove(s): s.assertIn('harmless copies accepted: 0', s.builder(new=('?good',), proved=(HOME,))[4])
    def test_builder_names(s):
        t = open(s.B, encoding='utf-8').read(); s.assertRegex(t, r'(?m)^import .*\bglob\b'); s.assertIn("'--harmless', default=''", t); s.assertIn("'harmless_copy.py'): shutil.copy", t)

@unittest.skipUnless(os.environ.get('HARMLESS_REAL'), 'HARMLESS_REAL names no list of real objects')
class Real(unittest.TestCase):
    def test_real(s):
        root = os.environ['FABLE_ROOT']; os.environ.setdefault('PK_LEAF_INDEX', os.path.join(TMP, 'leaf_index.tsv')); order = H.Order(root)
        for l in open(os.environ['HARMLESS_REAL'], encoding='utf-8').read().splitlines():
            if not l or l[0] == '#': continue
            name, want, kit, row, leaf, home, sym, o, ho = l.split('\t'); r = H.check(kit, row, home, sym, o, H.pk_all(root, o, row, leaf), ho, root, order); print('  %-46s %s' % (name, r[:230] or 'accepted'))
            with s.subTest(name): s.assertTrue(r == '' if want == 'OK' else r.startswith(want), r)
    def test_real_order(s):
        """the tree's own order files: a known pair both ways round, a known ring, a pair not known yet, a thin row"""
        root = os.environ['FABLE_ROOT']; O = H.Order(root); rd = lambda f: [l.rstrip('\n').split('\t') for l in open(os.path.join(root, 'rebuild/oracles', f), encoding='utf-8')][1:]
        a, b = rd('link_order_first.tsv')[0][:2]; x = O.why(b, a, SYM); s.assertEqual(O.why(a, b, SYM), ''); s.assertIn('No order can be made', x); print('  known pair, wrong way round: ' + x[:330])
        r = rd('link_order_rings.tsv'); print('  known ring: ' + (O.why(r[0][0], r[0][1], SYM) or O.why(r[0][1], r[0][0], SYM))[:330] if r else '  no known ring')
        new = max((q for q in O.pos if q in O.src), key=O.pos.get); x = O.why(new, '0070b240', SYM); s.assertIn('stands on line', x); print('  the last row as home: ' + x[:420])
        T = next(q for q in sorted(O.src) if q not in O.pos and O.read(q)); print('  thin row as the row: 0x%s: %s' % (T, O.why('0070aa50', T, SYM) or 'home first'))

MUTANTS = [("if len(R) != 1: return 'a) DIFF", "if len(R) < 1: return 'a) DIFF"), ("if not R[0][3].strip()", "if False"), ("if len(L) != 1: return None", "if len(L) < 1: return None"), ("if a != an or b != bn", "if a != an"), ("if a != an or b != bn", "if b != bn"),
    ("if not runs or not an or not bn", "if not an or not bn"), ("if not runs or not an or not bn", "if not runs"), ("if not y or x > y", "if x > y"), ("if len(items) != y - x or len(at) != y - x", "if len(items) != y - x"), ("if len(items) != y - x or len(at) != y - x", "if False"),
    ("(\\S.{7,})', t)", "(.*)', t)"), ("if any(int(r, 16) >= size for r in at)", "if False"), ("P[0][0] != 'NEQ' or ", ""), ("or low(P[0][2]) != home: return 'e)", "or False: return 'e)"), ("if len(P) != 1 or", "if not P or"), ("if P[0][4] != 'pickany'", "if False"),
    ("if not leaf_ok(root, obj, row, pktext)", "if False"), ("if v != 'GATE2 OK'", "if False"), ("s.sel.get(sc) != 2", "s.sel.get(sc) not in (1, 2)"), ("if not s.sec[sc - 1][9] & 0x1000 or s.sel", "if s.sec[sc - 1][9] & 0x1000 and s.sel"),
    ("if not OL.wrong(", "if True or not OL.wrong("), ("if not OL.wrong(", "if OL.wrong("), ("key=s.pos.get)", "key=str)"), ("if hu == ru: return", "if False: return"), ("if not u: return", "if False: return"), ("if not s.pos: return", "if False: return"), ("if home not in s.src: return", "if False: return"),
    ("if len(code) == 1 else ''", "if code else ''"), ("OL.owner(a, s.pos, s.read)", "(a if a in s.pos else '')"), ("OL.owner(a, s.pos, s.read)", "OL.owner(a, s.pos)"), ("if (home, row) in rings: return", "if False: return"), ("rings, [(home, row)])", "rings, [])"), ("if got != want", "if False"),
    ("+ o.raw(c))", ")"), ("'' if priv and sc > 0 else ANON.sub('?A0x', name)", "''"), ("'' if priv and sc > 0 else ANON.sub('?A0x', name)", "name"), ("ANON.sub('?A0x', name)", "name"), ("            if sc > 0: add(sc)\n", "            if sc > 0: num.setdefault(sc, 0)\n"),
    ("if hk is None: return", "if False: return"), ("if not leaf_ok(root, home_obj, home", "if False and not leaf_ok(root, home_obj, home"), ("if not o.referred(k)", "if False"), ("and not s.name(j).startswith('.debug')", "and True"), ("if j not in mine and", "if"),
    ("0x%s 0x%s: \\S.{10,}'", "0x%s 0x%s'"), ("% (row, home), t, re.M", "% (row, '.*'), t, re.M"), ("if not home_obj or not os.path.isfile(home_obj)", "if False"), ("== ['home', 'row', 'symbol', 'reason']", "is not None")]
CALLERS = [('B', "if why: keepg.append(g); a._pkwhy[(o, g[1])] = 'refused", "if False: keepg.append(g); a._pkwhy[(o, g[1])] = 'refused"), ('B', "HARM.named(a.harmless, o, g[0], g[1]): keepg.append(g); continue", "HARM.named(a.harmless, o, g[0], g[1]): continue"),
    ('B', "if d[0] in ok]   # --harmless", "]   # --harmless"), ('B', "if lost: sys.exit('--harmless", "if False: sys.exit('--harmless"), ('B', " + sorted(g for g in neq(nk, {}) - set(gained)", " + sorted(g for g in []"), ('B', "if g in neq(hk, {}) and HARM.named(a.harmless, o, g[0], g[1])", "if g in neq(hk, {})"), ('B', "csv, glob,", "csv,"),
    ('G', "if python3 -B $KT/harmless_copy.py check", "if true || python3 -B $KT/harmless_copy.py check"), ('G', "\"$sym\"; then printf '%s\\t%s\\n' \"$t\" \"$sym\" >> $L/pk/gained_$1.keep; continue; fi", "\"$sym\"; then continue; fi"), ('G', "HARMLESS_refused.txt; printf '%s\\t%s\\n' \"$t\" \"$sym\" >> $L/pk/gained_$1.keep; fi", "HARMLESS_refused.txt; fi"),
    ('G', "harmless $a $o; neq=$((neq + $(grep -c . $L/pk/gained_$a.tsv))); cp", "neq=$((neq + $(grep -c . $L/pk/gained_$a.tsv))); cp"), ('G', "[ -s $NR/DIFFCOPY_REF.tsv ] && [ -s $L/pk/gained_$1.tsv ]", "[ -s $L/pk/gained_$1.tsv ]")]
def mutants():
    t = open(MOD, encoding='utf-8').read(); d = os.path.join(TMP, 'mut'); os.makedirs(d); left = []; n = 0
    for i, (a, b) in enumerate(MUTANTS):
        if a == b: continue
        if t.count(a) < 1: left.append('%d: text not found: %s' % (i, a[:60])); continue
        n += 1; p = os.path.join(d, 'm%d.py' % i); open(p, 'w', encoding='utf-8').write(t.replace(a, b, 1)); e = dict(os.environ, HARMLESS_MODULE=p); e.pop('HARMLESS_REAL', None)
        if subprocess.run([sys.executable, os.path.abspath(__file__)], capture_output=True, env=e).returncode == 0: left.append('%d: not noticed: %s -> %s' % (i, a[:70], b[:50]))
    for i, (w, x, y) in enumerate(CALLERS):
        v, f = {'B': ('HARMLESS_BUILDER', Callers.B), 'G': ('HARMLESS_GATE', Callers.G)}[w]; t = open(f, encoding='utf-8').read()
        if t.count(x) != 1: left.append('caller %d: text found %d times: %s' % (i, t.count(x), x[:60])); continue
        n += 1; p = os.path.join(d, 'c%d' % i); open(p, 'w', encoding='utf-8').write(t.replace(x, y)); e = dict(os.environ); e[v] = p; e.pop('HARMLESS_REAL', None)
        if subprocess.run([sys.executable, os.path.abspath(__file__)], capture_output=True, env=e).returncode == 0: left.append('caller %d: not noticed: %s -> %s' % (i, x[:70], y[:50]))
    print('mutants %d, noticed %d' % (n, n - sum('not noticed' in x for x in left)) + ''.join('\n  ' + x for x in left)); return bool(left)
if __name__ == '__main__':
    try:
        if '--mutants' in sys.argv: sys.exit(mutants())
        unittest.main(warnings='ignore')
    finally: shutil.rmtree(TMP, True)
