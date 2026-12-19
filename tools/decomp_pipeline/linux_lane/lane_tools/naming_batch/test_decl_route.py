#!/usr/bin/env python3
"""test_decl_route.py: unit tests of the decl route (decl_check.py, pipeline5/pl_decledit.py, pipeline5/pl_gthin.py, pl_decl.sh's helpers)
on synthetic inputs, one test (or group) per fix of decl route v3:
  T1  link-log parser takes the MANGLED symbol (LNK2005 / LNK2019 / LNK2001, `(void)`, `(int,int)`, bare C names)
  T2  link fails closed (lnk.py exit, no log, fatal errors other than LNK1169, no image, LNK1169 without LNK2005, fresh dir per symbol)
  T3  plan refusals: home == copy, mutual homes / home is a planned copy of the symbol, home census self != symbol (home_not_self note)
  T4  DECL.tsv / GTHIN.tsv reader: extra field (the DictReader None key), short row, missing column, empty field, scratch path, address
  T5  retry filter by column name (copy not first; GTHIN grow / home); T5b a row in both DECL.tsv and GTHIN.tsv is refused
  T6  applied-vs-skipped: a skipped symbol leaves the row's other symbol to prove; summary counts by (copy, symbol)
  T7  rule 4 copy policy (pick-any copy only with the flag, selection 2 only, home strong); rule (c) with the selection aside
  T8  editor: #define refusals (single-line define with trailing text, continued macro, in-class macro body), preprocessor line kept,
      in-class / inline only with --pickany (initializer list dropped), wrong overload refused, template refused
  T9  ??_G thin step: home edit (exactly one dtor line, not in a #define), thin text (FB310 form), shared-header check
  T10 relative paths in pl_decl.sh (realpath before p5_reset) and its retry on a pl_regrade error (static checks of the script)
  C*  with the compiler env (FABLE_ROOT + the lane's wine VC7.1; skipped otherwise): real objects for strength / rest_equal (and file-static data only the copy read) /
      rest_equal changed= / link_home (dup on a (void) symbol, unresolved, missing or corrupt home, stale directory, lnk.py crash) / selection 2.
Run: python3 test_decl_route.py [-v]   (from anywhere; FABLE_ROOT must name a worktree for the C* tests and the editor import)"""
import os, sys, shutil, subprocess, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(HERE); P5 = os.path.join(LT, 'pipeline5')
sys.path.insert(0, HERE); sys.path.insert(0, P5); sys.path.insert(0, P5 + '/autoport'); sys.dont_write_bytecode = True
import decl_check as DC   # noqa: E402
import pl_gthin as GT     # noqa: E402

TMP = tempfile.mkdtemp(prefix='decl_route_test_')

def w(name, text):
    p = os.path.join(TMP, name); open(p, 'w').write(text); return p

L2005 = 'home.obj : error LNK2005: "public: __thiscall A::A(void)" (??0A@@QAE@XZ) already defined in r_head.obj'
L2005b = 'h.obj : error LNK2005: "public: void __thiscall A::q(int,int)" (?q@A@@QAEXHH@Z) already defined in n.obj'
L2019 = ('copy_unres.obj : error LNK2019: unresolved external symbol "public: void __thiscall A::f(void)const " (?f@A@@QBEXXZ) '
         'referenced in function "void __cdecl g(struct A const *)" (?g@@YAXPBUA@@@Z)')
L2001 = 'x.obj : error LNK2001: unresolved external symbol "public: static int A::n" (?n@A@@2HA)'
LC5 = 'b.obj : error LNK2005: _helper already defined in a.obj'
LC19 = 'b.obj : error LNK2019: unresolved external symbol _ext_fn referenced in function _caller'
LC01 = 'b.obj : error LNK2001: unresolved external symbol _ext_var'
F1169 = r'Z:\x\lnk.dll : fatal error LNK1169: one or more multiply defined symbols found'
F1181 = "LINK : fatal error LNK1181: cannot open input file 'Z:\\x\\nonexist.obj'"
F1107 = r'Z:\x\corrupt.obj : fatal error LNK1107: invalid or corrupt file: cannot read at 0x0'


class T1Parser(unittest.TestCase):
    def test_mangled_names(self):
        p = DC.parse_link('\n'.join([L2005, L2005b, L2019, L2001, LC5, LC19, LC01, F1169]))
        self.assertEqual(p['dup'], {'??0A@@QAE@XZ', '?q@A@@QAEXHH@Z', '_helper'})
        self.assertEqual(p['unres'], {'?f@A@@QBEXXZ', '?n@A@@2HA', '_ext_fn', '_ext_var'})   # not ?g (the referencing function), not 'void'
        self.assertEqual(p['fatal'], ['LNK1169'])
    def test_v2_regression(self):   # v2's regex gave 'void' / 'int,int': both must be gone
        p = DC.parse_link(L2005 + '\n' + L2005b)
        self.assertNotIn('void', p['dup']); self.assertNotIn('int,int', p['dup'])
    def test_anon_normalised(self):
        p = DC.parse_link('a.obj : error LNK2005: "int `anonymous namespace\'::v" (?v@?A0x1234abcd@@3HA) already defined in b.obj')
        self.assertEqual(p['dup'], {DC.N('?v@?A0xffffffff@@3HA')})


class T2FailClosed(unittest.TestCase):
    def test_link_ran(self):
        self.assertFalse(DC.link_ran('', 1, True)[0])                       # lnk.py crashed (KeyError, timeout ...)
        self.assertFalse(DC.link_ran(None, 0, True)[0])                     # no link.log from this run
        self.assertFalse(DC.link_ran(F1181, 0, False)[0])                   # missing input
        self.assertFalse(DC.link_ran(F1107, 0, False)[0])                   # corrupt input
        self.assertFalse(DC.link_ran('', 0, False)[0])                      # linker never ran (FABLE_WINE=true): empty log, no image
        self.assertFalse(DC.link_ran(F1169, 0, False)[0])                   # LNK1169 with no readable LNK2005
        self.assertTrue(DC.link_ran(L2005 + '\n' + F1169, 0, False)[0])     # duplicates: readable, the caller decides
        self.assertTrue(DC.link_ran(L2019, 0, True)[0])                     # /FORCE:UNRESOLVED image
        self.assertFalse(DC.link_ran(L2005 + '\n' + F1169 + '\n' + F1181, 0, False)[0])
    def test_dir_per_symbol(self):
        a = DC.lnk_dir('/o', '00401000_00402000', '?f@A@@QAEXXZ'); b = DC.lnk_dir('/o', '00401000_00402000', '?g@A@@QAEXXZ')
        self.assertNotEqual(a, b); self.assertTrue(os.path.basename(a).startswith('lnk_00401000_00402000_'))
    def test_link_home_reads_parser(self):   # link_home on a canned _lnk: dup / unresolved of the listed symbol, gained over HEAD
        logs = {}
        real = DC._lnk
        try:
            DC._lnk = lambda out, objs: (logs[out], '') if logs.get(out) is not None else (None, 'no link')
            logs['/o'] = L2019 + '\n'; self.assertFalse(DC.link_home('/o', 'n', 'h', ['?f@A@@QBEXXZ'])[0])
            logs['/o'] = L2005 + '\n' + F1169; self.assertFalse(DC.link_home('/o', 'n', 'h', ['??0A@@QAE@XZ'])[0])
            logs['/o'] = L2005b + '\n' + F1169; logs['/o_head'] = L2005 + '\n' + F1169
            r = DC.link_home('/o', 'n', 'h', ['?x@@YAXXZ'], 'hd'); self.assertFalse(r[0]); self.assertIn('?q@A@@QAEXHH@Z', r[1])   # gained
            logs['/o'] = L2005 + '\n' + F1169; self.assertTrue(DC.link_home('/o', 'n', 'h', ['?x@@YAXXZ'], 'hd')[0])        # HEAD's own clash
            logs['/o_head'] = None; self.assertFalse(DC.link_home('/o', 'n', 'h', ['?x@@YAXXZ'], 'hd')[0])                   # HEAD link failed
        finally:
            DC._lnk = real


class T3Plan(unittest.TestCase):
    def rows(self, *l): return [dict(copy=c, symbol=s, home=h, home_not_self=n) for c, s, h, n in l]
    def test_refusals(self):
        selfs = {'00000002': 'X', '00000003': 'X', '00000005': 'Y', '00000006': 'Z'}
        rs = self.rows(('00000001', 'X', '00000001', ''),     # self-home
                       ('0000000a', 'X', '0000000b', ''), ('0000000b', 'X', '0000000a', ''),   # mutual homes
                       ('00000004', 'X', '00000002', ''),     # good
                       ('00000007', 'Y', '00000006', ''),     # home self is Z, no reason
                       ('00000008', 'Y', '00000006', 'the shared helper is the home body (census leaf is its caller)'))
        bad, notes = DC.plan_refusals(rs, selfs.get)
        self.assertIn(('00000001', 'X'), bad); self.assertIn(('0000000a', 'X'), bad); self.assertIn(('0000000b', 'X'), bad)
        self.assertNotIn(('00000004', 'X'), bad); self.assertIn(('00000007', 'Y'), bad)
        self.assertNotIn(('00000008', 'Y'), bad); self.assertIn(('00000008', 'Y'), notes)
    def test_chain(self):   # c1 -> c2 (c2 itself a planned copy of X) -> h
        bad, _ = DC.plan_refusals(self.rows(('00000011', 'X', '00000012', ''), ('00000012', 'X', '00000013', '')), {'00000012': 'X', '00000013': 'X'}.get)
        self.assertIn(('00000011', 'X'), bad); self.assertNotIn(('00000012', 'X'), bad)


class T4Reader(unittest.TestCase):
    H = 'copy\tsymbol\thome\tbasis\n'
    def test_good(self):
        rows, e = DC.read_tsv(w('g.tsv', self.H + '00401000\t?f@A@@QAEXXZ\t00402000\tcensus pair\n'), ('copy', 'symbol', 'home'))
        self.assertEqual(e, ''); self.assertEqual(rows[0]['home'], '00402000')
    def test_errors(self):
        req = ('copy', 'symbol', 'home')
        for name, text in (('extra', self.H + '00401000\t?f\t00402000\tb\tSURPLUS\n'), ('short', self.H + '00401000\t?f\n'),
                           ('nohome', 'copy\tsymbol\n00401000\t?f\n'), ('empty', self.H + '00401000\t\t00402000\tb\n'),
                           ('scratch', self.H + '00401000\t?f\t00402000\tsee /tmp/claude-0/x\n'),
                           ('winpath', self.H + '00401000\t?f\t00402000\tZ:\\tmp\\x\n'), ('addr', self.H + 'zz401000\t?f\t00402000\tb\n'),
                           ('hdronly', '')):
            rows, e = DC.read_tsv(w('e_%s.tsv' % name, text), req)
            self.assertTrue(e, name); self.assertEqual(rows, [], name)
    def test_validate_cli(self):
        d = w('v.tsv', self.H + '00401000\t?f\t00402000\tb\tX\n')
        r = subprocess.run([sys.executable, os.path.join(HERE, 'decl_check.py'), 'validate', d], capture_output=True, text=True)
        self.assertNotEqual(r.returncode, 0)


class T5Drop(unittest.TestCase):
    def test_by_name(self):
        p = w('d.tsv', 'symbol\tcopy\thome\n?a\t00401000\t00402000\n?b\t00403000\t00402000\n')
        self.assertEqual(DC.drop_rows(p, ['00401000'], ['copy']), 1)
        self.assertEqual(open(p).read().splitlines(), ['symbol\tcopy\thome', '?b\t00403000\t00402000'])
    def test_gthin(self):
        p = w('gt.tsv', 'grow\thome\n00d16440\t00d16380\n00d16090\t00d15fc0\n00d15a20\t00d15940\n')
        self.assertEqual(DC.drop_rows(p, ['00d16380', '00D16090'], ['grow', 'home']), 2)
        self.assertEqual(open(p).read().splitlines()[1:], ['00d15a20\t00d15940'])


class T5bCross(unittest.TestCase):
    def test_cross(self):
        d = [dict(copy='00401000', symbol='?a', home='00402000')]
        self.assertEqual(DC.cross_check(d, [dict(grow='00403000', home='00404000')]), '')
        self.assertTrue(DC.cross_check(d, [dict(grow='00401000', home='00404000')]))   # a copy row is also a ??_G row
        self.assertTrue(DC.cross_check(d, [dict(grow='00403000', home='00401000')]))   # a copy row is also a ??_G home
        self.assertTrue(DC.cross_check(d, [dict(grow='00402000', home='00404000')]))   # a DECL home becomes a thin row


class T6Applied(unittest.TestCase):
    def test_skip_keeps_other(self):
        rs = [dict(copy='00401000', symbol='?a', home='00402000'), dict(copy='00401000', symbol='?b', home='00402000')]
        sk = w('s.tsv.skipped', '00401000\t?b\tanother overload\n')
        self.assertEqual(DC.applied(rs, sk), {('00401000', '?a')})
        cl, part = DC.decl_summary(rs + [dict(copy='00405000', symbol='?a', home='00402000')], {('00401000', '?a')})
        self.assertEqual((cl, part), ([], ['?a']))
        cl, part = DC.decl_summary(rs, {('00401000', '?a')}); self.assertEqual((cl, part), (['?a'], []))


class T7Policy(unittest.TestCase):
    def test_policy(self):
        st, p2, p5 = dict(comdat=False, sel=0), dict(comdat=True, sel=2), dict(comdat=True, sel=5)
        self.assertEqual(DC.copy_policy(st, 'strong'), ''); self.assertEqual(DC.copy_policy(dict(comdat=True, sel=1), 'pickany'), '')
        self.assertTrue(DC.copy_policy(p2, 'strong'))                       # no flag
        self.assertEqual(DC.copy_policy(p2, 'strong', True), '')            # rule 4
        self.assertTrue(DC.copy_policy(p2, 'pickany', True))                # pick-any vs pick-any stays
        self.assertTrue(DC.copy_policy(p5, 'strong', True))                 # only selection 2
        self.assertTrue(DC.copy_policy(None, 'strong', True))

    def test_rule_c_selection_aside(self):   # rule 4: rule (c) reads comdat_cmp with the selection aside, nothing else
        out = 'selection\t2\t1\tDIFF\nsize\t16\t16\tsame\nvalue\t0\t0\tsame\nbytes\ta\ta\tsame\nrelocs\t0\t0\tsame\nDIFFERENT\n'
        self.assertTrue(DC.same_but_selection(out))
        self.assertFalse(DC.same_but_selection(out.replace('bytes\ta\ta\tsame', 'bytes\ta\tb\tDIFF')))
        self.assertFalse(DC.same_but_selection(out.replace('relocs\t0\t0\tsame', 'relocs\t0\t1\tDIFF')))
        self.assertFalse(DC.same_but_selection('size\t16\t20\tDIFF\nDIFFERENT\n'))


def editor():
    if not os.environ.get('FABLE_ROOT'): return None
    try:
        import pl_decledit as E; __import__("autoport")
        return E
    except Exception: return None


@unittest.skipIf(editor() is None, 'FABLE_ROOT unset or autoport not importable')
class T8Editor(unittest.TestCase):
    def setUp(self): self.E = editor()
    def test_single_line_define(self):   # REVIEW_v2 1.4: v2 printed DECL and copied the define's tail out of the macro
        t = 'struct CFoo { unsigned long Release(); int x; };\n#define IMPL_RELEASE unsigned long CFoo::Release() { return x; } int trailing_after = 1;\nIMPL_RELEASE\n'
        nt, why = self.E.edit(t, 'CFoo', 'Release', 0)
        self.assertIsNone(nt); self.assertIn('#define', why)
    def test_continued_macro(self):
        t = 'struct CFoo { unsigned long Release(); int x; };\n#define IMPL \\\n unsigned long CFoo::Release() \\\n { return x; }\nIMPL\n'
        self.assertIsNone(self.E.edit(t, 'CFoo', 'Release', 0)[0])
    def test_inclass_macro_even_with_pickany(self):
        t = '#define DECL_REL \\\n    unsigned long Release() { return 1; }\nstruct CFoo { DECL_REL\n    unsigned long Other(); };\n'
        nt, why = self.E.edit(t, 'CFoo', 'Release', 0, pickany=True)
        self.assertIsNone(nt)
    def test_pragma_kept(self):
        t = 'struct A { void f(); int x; };\n#pragma auto_inline(off)\nvoid A::f() { x++; }\nint g;\n'
        nt, kind = self.E.edit(t, 'A', 'f', 0)
        self.assertEqual(kind, 'delete'); self.assertIn('#pragma auto_inline(off)', nt); self.assertNotIn('x++', nt); self.assertIn('int g;', nt)
    def test_inclass_needs_flag(self):
        t = 'struct A {\n    A() : x(1), y(2) { }\n    int get() const { return x; }\n    int x, y;\n};\n'
        self.assertIsNone(self.E.edit(t, 'A', 'get', 0)[0])
        nt, kind = self.E.edit(t, 'A', 'get', 0, pickany=True)
        self.assertEqual(kind, 'inclass'); self.assertIn('int get() const;', nt); self.assertNotIn('return x', nt)
        nt, kind = self.E.edit(t, 'A', 'A', 0, pickany=True)
        self.assertEqual(kind, 'inclass'); self.assertIn('    A();\n', nt); self.assertNotIn('y(2)', nt)
    def test_inline_needs_flag(self):
        t = 'struct A { int f(); int x; };\ninline int A::f() { return x; }\n'
        self.assertIsNone(self.E.edit(t, 'A', 'f', 0)[0])
        nt, kind = self.E.edit(t, 'A', 'f', 0, pickany=True)
        self.assertEqual(kind, 'delete'); self.assertNotIn('return x', nt)
    def test_overload(self):   # REVIEW_v2 1.10: h(int) asked, find_def returns the h(int,int) body
        t = 'struct A { void h(int); void h(int, int); int x; };\nvoid A::h(int a) { x = a; }\nvoid A::h(int a, int b) { x = a + b; }\n'
        nt, why = self.E.edit(t, 'A', 'h', 1)
        self.assertIsNone(nt); self.assertIn('overload', why)
    def test_template(self):
        t = 'template <class T> struct A { void f(); };\ntemplate <class T> void A<T>::f() { }\n'
        self.assertIsNone(self.E.edit(t, 'A', 'f', 0, pickany=True)[0])


class T9Gthin(unittest.TestCase):
    HOME = ('namespace NScript { struct CQ { class CBH_X : public CEntityScriptBase\n    {\n    public:\n        CBH_X(int);\n'
            '        virtual ~CBH_X();\n        static int Alloc(int);\n    };\n}; }\nint NScript::CQ::CBH_X::Alloc(int a) { return a; }\n')
    def test_home_edit(self):
        nt, why = GT.home_edit(self.HOME, 'CBH_X')
        self.assertEqual(why, ''); self.assertNotIn('~CBH_X', nt); self.assertEqual(len(nt.splitlines()), len(self.HOME.splitlines()) - 1)
        self.assertIsNone(GT.home_edit(self.HOME.replace('CBH_X(int);', 'CBH_X(int);\n        virtual ~CBH_X();'), 'CBH_X')[0])   # two lines
        self.assertIsNone(GT.home_edit(self.HOME.replace('virtual ~CBH_X();', ''), 'CBH_X')[0])                                 # none
        self.assertIsNone(GT.home_edit('#define M \\\n        virtual ~CBH_X(); \\\n    int y;\n', 'CBH_X')[0])                   # in a #define
        self.assertIsNone(GT.home_edit(self.HOME + 'NScript::CQ::CBH_X::~CBH_X() { }\n', 'CBH_X')[0])                          # defined: not stray
    def test_thin_text(self):
        g = ('// NScript::CQ::CBH_X::`scalar deleting destructor\'(unsigned int flags) -- the implicit dtor\n// Leaf: ??_GCBH_X@CQ@NScript@@UAEPAXI@Z\n'
             '// Retail: Fable.exe (TLC, VC7.1) @ 0x00D16440, 30 bytes\n// Shape: the deleting destructor is emitted with the vtable\n//   continued shape text\n'
             'class CGameScriptInterfaceBase;\n#include "engine/CCountedPointer.h"\nint body;\n')
        tt, why = GT.thin_text(g, '00d16380', '00/d1/NScriptCQBountyHuntScriptCBHGangLeader_Alloc_00d16380.cpp')
        self.assertEqual(why, '')
        self.assertEqual([l for l in tt.splitlines() if not l.startswith('//')], ['#include "../src/compiled/00/d1/NScriptCQBountyHuntScriptCBHGangLeader_Alloc_00d16380.cpp"'])
        self.assertIn('// Retail: Fable.exe', tt); self.assertNotIn('Shape:', tt); self.assertNotIn('continued shape', tt)
        self.assertIn('Option S: one retail compiland.', tt); self.assertIn('0x00D16380', tt)
        self.assertIsNone(GT.thin_text('// Leaf: ?Alloc@X@@SIHH@Z\nint a;\n', 'x', 'y')[0])   # not a ??_G row
    def test_header_declares(self):
        d = os.path.join(TMP, 'inc'); os.makedirs(d + '/engine', exist_ok=True)
        open(d + '/engine/CBH_Y.h', 'w').write('class CBH_Y { public: virtual ~CBH_Y(); };\n')
        self.assertEqual(GT.header_declares(d, 'CBH_Y'), ['engine/CBH_Y.h']); self.assertEqual(GT.header_declares(d, 'CBH_X'), [])
        self.assertEqual(GT.gclass('??_GCBH_X@CQ@NScript@@UAEPAXI@Z'), 'CBH_X'); self.assertIsNone(GT.gclass('?Alloc@X@@SIHH@Z'))


class T10Script(unittest.TestCase):
    def test_pl_decl_sh(self):
        t = open(os.path.join(P5, 'pl_decl.sh')).read()
        i_reset = t.index('p5_reset;')
        for v in ('DIN', 'HAND', 'GIN'): self.assertLess(t.index('%s=$(realpath -e -- "$%s")' % (v, v)), i_reset, v)
        self.assertLess(t.index('decl_check.py" validate'), i_reset)
        self.assertIn('mkdir -p "${FABLE_CENSUS_CACHE', t)
        self.assertIn('decl_check.py" drop "$K/DECL.tsv" copy', t); self.assertNotIn("split('\\t')[0]", t)
        self.assertRegex(t, r'if \[ -n "\$err" \]; then.*\n.*\n\s*continue')
        self.assertIn('err=err', open(os.path.join(P5, 'pl_regrade.py')).read())
        r = subprocess.run(['bash', '-n', os.path.join(P5, 'pl_decl.sh')], capture_output=True, text=True); self.assertEqual(r.returncode, 0, r.stderr)


# ---------- compiler tests (real VC7.1 objects)
def _cc(name, src):
    p = w(name + '.cpp', src); o = os.path.join(TMP, name + '.obj')
    r = subprocess.run([sys.executable, '-I', os.path.join(LT, 'c32x/fx/cc.py'), p, o], capture_output=True, text=True)
    return o if r.returncode == 0 and os.path.exists(o) else None

def compiler_ok():
    if not os.environ.get('FABLE_ROOT') or os.environ.get('DECL_TEST_NO_CC'): return False
    try: return _cc('probe', 'int probe_fn(int a) { return a + 1; }\n') is not None
    except Exception: return False

CC = compiler_ok()
HOMEC = 'struct A { A(); void f(); int g() const; int x; };\nA::A() : x(1) {}\nvoid A::f() { x++; }\n'
HEADC = '#pragma auto_inline(off)\nstruct A { A(); void f(); int g() const; int x; };\nvoid A::f() { x++; }\nint leaf(int v) { A* a = (A*)&v; a->f(); return a->x + v; }\n'
NEWC = '#pragma auto_inline(off)\nstruct A { A(); void f(); int g() const; int x; };\nint leaf(int v) { A* a = (A*)&v; a->f(); return a->x + v; }\n'


@unittest.skipUnless(CC, 'no compiler env (FABLE_ROOT + lane wine VC7.1)')
class C1Objects(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.home, cls.head, cls.new = _cc('home', HOMEC), _cc('head', HEADC), _cc('new', NEWC)
        cls.unres = _cc('unres', NEWC + 'int u(const A* a) { return a->g(); }\n')
        cls.extra = _cc('extra', NEWC + 'int extra_fn() { return 3; }\n')
    def test_strength_rest(self):
        self.assertEqual(DC.strength(self.head, '?f@A@@QAEXXZ'), 'strong'); self.assertEqual(DC.strength(self.new, '?f@A@@QAEXXZ'), 'undefined')
        self.assertEqual(DC.rest_equal(self.head, self.new, ['?f@A@@QAEXXZ']), (True, ''))
        self.assertFalse(DC.rest_equal(self.head, self.extra, ['?f@A@@QAEXXZ'])[0])     # a newly defined function
    def test_static_data_of_the_copy(self):   # a file-static table only the deleted copy read goes with it (0x007B3120's TIME_FOR_APOLOGY_IN_SECONDS)
        pre = '#pragma auto_inline(off)\nstruct A { void f(); int x; };\nstatic const int TBL[4] = { 3, 5, 7, 11 };\n'
        lf = 'int leaf(int v) { A* a = (A*)&v; a->f(); return a->x + v; }\n'
        h = _cc('sh', pre + 'void A::f() { x += TBL[x & 3]; }\n' + lf); n = _cc('sn', pre + lf)
        self.assertEqual(DC.rest_equal(h, n, ['?f@A@@QAEXXZ']), (True, ''))
        # negative: two copies read the table, both are deleted, `gone` lists one: the table's section is not only `gone`'s
        h2 = _cc('sh2', pre + 'void A::f() { x += TBL[x & 3]; }\nint g2(int i) { return TBL[i & 3] + 1; }\n' + lf); n2 = _cc('sn2', pre + lf)
        self.assertEqual(DC.rest_equal(h2, n2, ['?f@A@@QAEXXZ', '?g2@@YAHH@Z']), (True, ''))
        ok, why = DC.rest_equal(h2, n2, ['?f@A@@QAEXXZ'])
        self.assertFalse(ok)
        ok, why = DC.rest_equal(h2, _cc('sn3', pre + 'int g2(int i) { return TBL[i & 3] + 1; }\n' + lf), ['?f@A@@QAEXXZ'])   # the table stays: equal
        self.assertTrue(ok, why)
        self.assertFalse(DC._static_only_for(*DC.read(h2), next(i for i, s in enumerate(DC.read(h2)[0]) if s['name'] == '.rdata' and not s['ch'] & 0x1000), {DC.N('?f@A@@QAEXXZ')}, set()))
    def test_link_dup_void(self):   # T1 on a real log: the HEAD copy of A::f(void) clashes with the home's
        ok, why = DC.link_home(os.path.join(TMP, 'l_dup'), self.head, self.home, ['?f@A@@QAEXXZ'])
        self.assertFalse(ok); self.assertIn('?f@A@@QAEXXZ', why)
        self.assertEqual(DC.link_home(os.path.join(TMP, 'l_ok'), self.new, self.home, ['?f@A@@QAEXXZ'], self.head), (True, ''))
    def test_link_unresolved(self):   # ?g@A@@QBEHXZ ((void) const) is defined nowhere
        ok, why = DC.link_home(os.path.join(TMP, 'l_un'), self.unres, self.home, ['?g@A@@QBEHXZ'])
        self.assertFalse(ok); self.assertIn('unresolved', why)
    def test_link_fail_closed(self):
        bad = w('corrupt.obj', 'not a COFF object')
        self.assertFalse(DC.link_home(os.path.join(TMP, 'l_miss'), self.new, os.path.join(TMP, 'nonexist.obj'), ['?f@A@@QAEXXZ'])[0])
        self.assertFalse(DC.link_home(os.path.join(TMP, 'l_bad'), self.new, bad, ['?f@A@@QAEXXZ'])[0])
        self.assertFalse(DC.link_home(os.path.join(TMP, 'l_bad2'), self.new, self.home, ['?f@A@@QAEXXZ'], bad)[0])
    def test_stale_dir_and_crash(self):   # a clean link.log + image left in the directory, then lnk.py dies (FABLE_ROOT unset)
        d = os.path.join(TMP, 'l_stale'); os.makedirs(d, exist_ok=True)
        open(d + '/link.log', 'w').write(''); open(d + '/lnk.dll', 'w').write('MZ')
        keep = os.environ.pop('FABLE_ROOT')
        try: ok, why = DC.link_home(d, self.new, self.home, ['?f@A@@QAEXXZ'])
        finally: os.environ['FABLE_ROOT'] = keep
        self.assertFalse(ok); self.assertIn('lnk.py exit', why)
    def test_rest_changed(self):   # the ??_G home: the deleting destructor may differ, nothing else
        base = 'struct Base { virtual ~Base(); int b; };\n'
        h = _cc('gh', base + 'struct B : Base { B(); virtual ~B(); };\nB::B() {}\n')
        n = _cc('gn', base + 'struct B : Base { B(); };\nB::B() {}\n')
        self.assertFalse(DC.rest_equal(h, n, ())[0])
        self.assertEqual(DC.rest_equal(h, n, (), changed=['??_GB@@UAEPAXI@Z']), (True, ''))
        n2 = _cc('gn2', base + 'struct B : Base { B(); };\nB::B() {}\nint more() { return 2; }\n')
        self.assertFalse(DC.rest_equal(h, n2, (), changed=['??_GB@@UAEPAXI@Z'])[0])
    def test_selection2(self):   # rule 4 reads the real selection of an in-class (pick-any) copy
        o = _cc('pk', 'struct P { int get() const { return v; } int v; };\nint (P::*pf)() const = &P::get;\n')
        d = DC.definition(o, '?get@P@@QBEHXZ')
        self.assertEqual((d['comdat'], d['sel']), (True, 2)); self.assertEqual(DC.strength(o, '?get@P@@QBEHXZ'), 'pickany')
        self.assertEqual(DC.copy_policy(d, DC.strength(self.home, '?f@A@@QAEXXZ'), True), '')
        self.assertTrue(DC.copy_policy(d, 'strong', False))


if __name__ == '__main__':
    import warnings; warnings.simplefilter('ignore', ResourceWarning)
    try: unittest.main(verbosity=2 if '-v' in sys.argv else 1, argv=[sys.argv[0]], warnings='ignore')
    finally: shutil.rmtree(TMP, ignore_errors=True)
