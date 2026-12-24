#!/usr/bin/env python3
"""test_used_copies.py: a class table's use of a ??_G copy counts, and a copy without a home is reported (used_copies_scan.py, used_copies_refs.py,
pk_all.py --class-tables). The object files and the exe are written by this test; no game file is read, nothing here comes from Fable.exe.
With $FABLE_VC71 set, the last test compiles SOURCE and checks that the real compiler writes the weak external as the written objects have it."""
import csv, os, struct, subprocess, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); PIPE = os.path.normpath(os.path.join(HERE, '../../..')); LANE = os.path.dirname(HERE)
SOURCE = '''struct A { virtual ~A(); }; struct B { virtual ~B(); };
inline B::~B() { }
struct C : B { C(); };
C::C() { }
'''
BASE = 0x400000; TEXT = 0x401000; DATA = 0x402000

def dtor(tag, at=None, target=0):
    """a small deleting destructor of this test's own making: call rel32 at +4, `tag` tells the forms apart; returns (code, relocation offset)"""
    b = bytes([0x56, 0x8b, 0xf1, 0xe8]) + struct.pack('<i', target - at - 8 if at else 0) + bytes([tag, 0x8b, 0xc6, 0x5e, 0xc2, 4, 0])
    return b, 4

def obj(path, funcs, tables, own):
    """funcs {name: (code, offset, called name)}, tables {name: weak name, its default}, own (name, [names it references])"""
    syms = []; idx = {}; secs = []
    def sym(n, val, sec, typ, cls, aux=b''):
        idx.setdefault(n, len(syms)); syms.append((n, val, sec, typ, cls, len(aux) // 18)); syms.extend([aux[i:i + 18] for i in range(0, len(aux), 18)])
    def section(kind, data, rel, name, typ):
        secs.append((kind, data, rel)); k = len(secs)
        sym(kind, 0, k, 0, 3, struct.pack('<IHHIHBxxx', len(data), len(rel), 0, 0, 0, 2)); sym(name, 0, k, typ, 2)
    for n, (code, off, to) in funcs.items(): section('.text', code, [(off, to, 0x14)], n, 0x20)
    for n, (weak, default) in tables.items(): section('.rdata', b'\0' * 4, [(0, weak, 6)], n, 0)
    n, refs = own; section('.text', b'\xb8\0\0\0\0' * len(refs) + b'\xc3', [(5 * i + 1, r, 6) for i, r in enumerate(refs)], n, 0x20)
    for weak, default in tables.values(): sym(weak, 0, 0, 0x20, 105, struct.pack('<II10x', idx[default], 2))
    for _, _, rel in secs:
        for _, to, _ in rel:
            if to not in idx: sym(to, 0, 0, 0x20, 2)
    strs = b''; out = b''; raw = b''; pos = 20 + 40 * len(secs); heads = b''
    for kind, data, rel in secs:
        flags = 0x60501020 if kind == '.text' else 0x40301040
        heads += struct.pack('<8sIIIIIIHHI', kind.encode(), 0, 0, len(data), pos, pos + len(data) if rel else 0, 0, len(rel), 0, flags)
        blob = data + b''.join(struct.pack('<IIH', o, idx[to], ty) for o, to, ty in rel); raw += blob; pos += len(blob)
    for s in syms:
        if isinstance(s, bytes): out += s; continue
        n = s[0].encode(); f = n.ljust(8, b'\0')
        if len(n) > 8: f = struct.pack('<II', 0, 4 + len(strs)); strs += n + b'\0'
        out += f + struct.pack('<IhHBB', *s[1:])
    open(path, 'wb').write(struct.pack('<HHIIIHH', 0x14c, len(secs), 0, pos, len(syms), 0, 0) + heads + raw + out + struct.pack('<I', 4 + len(strs)) + strs)

def exe(path, text, data):
    """a PE header with one code and one data section"""
    h = bytearray(0x400); h[0:2] = b'MZ'; struct.pack_into('<I', h, 0x3c, 0x80); h[0x80:0x84] = b'PE\0\0'
    struct.pack_into('<HHIIIHH', h, 0x84, 0x14c, 2, 0, 0, 0, 0xe0, 0x102); struct.pack_into('<I', h, 0x98 + 28, BASE)
    for k, (n, va, fl) in enumerate(((b'.text', TEXT, 0x60000020), (b'.rdata', DATA, 0x40000040))):
        struct.pack_into('<8sIIII12xI', h, 0x98 + 0xe0 + 40 * k, n, 0x1000, va - BASE, 0x1000, 0x400 + 0x1000 * k, fl)
    open(path, 'wb').write(bytes(h) + text.ljust(0x1000, b'\0') + data.ljust(0x1000, b'\0'))

class T(unittest.TestCase):
    def setUp(self):
        self.d = tempfile.TemporaryDirectory(); self.root = r = self.d.name; self.addCleanup(self.d.cleanup)
        def put(p, t):
            p = os.path.join(r, p); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w').write(t)
        # retail: ~A at 00401100, ??_GA at 00401200, ??_GB at 00401300, ??_GD at 00401400; class table of B at 00402000, of D at 00402010
        t = bytearray(0x1000); dt = bytearray(0x1000)
        for at in (0x401200, 0x401300, 0x401400): t[at - TEXT:at - TEXT + 15] = dtor(1, at, 0x401100)[0]
        struct.pack_into('<I', dt, 0, 0x401300); struct.pack_into('<I', dt, 0x10, 0x401400)
        self.exe = os.path.join(r, 'made.exe'); exe(self.exe, bytes(t), bytes(dt))
        put('rebuild/oracles/self_symbols.tsv', 'address\tsymbol\tstatus\tname\n00401100\t??1A@@UAE@XZ\tMATCH\t-\n00401200\t??_GA@@UAEPAXI@Z\tMATCH\t-\n00401500\t?own@@YAXXZ\tMATCH\t-\n')
        put('rebuild/oracles/reloc_bindings.tsv', 'symbol\ttarget\n??_7B@@6B@\t0x00402000\n??_7D@@6B@\t0x00402010\n')
        put('rebuild/oracles/auto-re-candidates.tsv', 'address\tname\tlength\n')
        put('rebuild/oracles/link_order_first.tsv', 'row_object\tmust_stand_before\tfunction\tbehaviour_of_the_copy\tname_used\n00401200\t00401500\t??_GA@@UAEPAXI@Z\tdiffers\tFalse\n')
        os.makedirs(os.path.join(r, 'obj'))
        G = lambda x: '??_G%s@@UAEPAXI@Z' % x
        # copies: A, B and C differ from the retail form (tag 2), D has it (tag 1); nothing but the class tables uses them. C's table has no known address. U is unused.
        obj(os.path.join(r, 'obj', '00401500.obj'), {G(x): dtor(1 if x == 'D' else 2) + ('??1A@@UAE@XZ',) for x in 'ABCDU'},
            {'??_7%s@@6B@' % x: ('??_E%s@@UAEPAXI@Z' % x, G(x)) for x in 'ABCD'}, ('?own@@YAXXZ', ['??_7%s@@6B@' % x for x in 'ABCD']))
        self.env = dict(os.environ, S=r, OBJ=os.path.join(r, 'obj'), OUT=os.path.join(r, 'out.tsv'), FABLE_EXE=self.exe, FABLE_ROOT=r, PYTHONPATH=PIPE, PYTHONDONTWRITEBYTECODE='1')
        self.env.pop('ROWS', None); self.env.pop('PK_LEAF_INDEX', None)
    def run_(self, *a):
        p = subprocess.run([sys.executable] + list(a), cwd=self.root, env=self.env, capture_output=True, text=True); self.assertEqual(p.returncode, 0, p.stderr[-800:]); return p.stdout
    def lines(self):
        self.log = self.run_(os.path.join(HERE, 'used_copies_scan.py')); self.run_(os.path.join(HERE, 'used_copies_refs.py'))
        return {r['function'][4:5]: r for r in csv.DictReader(open(self.env['OUT'] + '.refs'), delimiter='\t', quoting=csv.QUOTE_NONE)}
    def test_the_class_table_uses_the_copy(self):
        a = self.lines().get('A'); self.assertIsNotNone(a, 'the ??_G copy of A is not in the result'); self.assertEqual((a['home'], a['references_in_object']), ('00401200', '1')); self.assertEqual(a['result'], 'not in retail')
    def test_a_home_without_a_table_line_is_found_through_the_class_table(self):
        b = self.lines().get('B'); self.assertIsNotNone(b, 'the ??_G copy of B is passed over'); self.assertEqual((b['home'], b['behaviour'], b['result'], b['references_in_object']), ('00401300', 'class table', 'not in retail', '1'))
    def test_a_copy_without_any_home_is_reported(self):
        c = self.lines().get('C'); self.assertIsNotNone(c, 'the ??_G copy of C is passed over'); self.assertEqual((c['home'], c['result'], c['references_in_object']), ('-', 'not looked up', '1'))
    def test_an_equal_copy_gives_no_line_and_an_unused_one_is_counted(self):
        L = self.lines(); self.assertNotIn('D', L); self.assertNotIn('U', L); self.assertIn("('class table', 'equals the home now'): 1", self.log); self.assertIn("'not looked up, unused': 1", self.log)
    def test_a_broken_object_does_not_stop_the_run(self):   # 00401600 is empty, 00401700 is cut; 00401600 also stands in the list (first part)
        open(os.path.join(self.root, 'rebuild/oracles/link_order_first.tsv'), 'a').write('00401200\t00401600\t??_GA@@UAEPAXI@Z\tdiffers\tTrue\n')
        open(os.path.join(self.root, 'obj', '00401600.obj'), 'w').close(); d = open(os.path.join(self.root, 'obj', '00401500.obj'), 'rb').read()
        open(os.path.join(self.root, 'obj', '00401700.obj'), 'wb').write(d[:len(d) // 2]); self.assertIn('B', self.lines())
        L = [l.split('\t') for l in open(self.env['OUT'] + '.refs').read().splitlines()]; got = {(l[1], l[0], l[2], l[6]) for l in L if l[4] == 'object not readable'}
        self.assertEqual(got, {('00401600', '00401200', '??_GA@@UAEPAXI@Z', '?'), ('00401600', '-', '-', '?'), ('00401700', '-', '-', '?')})
        self.assertIn('not readable (a failed compile?): 00401600.obj', self.log)
    def test_pk_all(self):
        P = os.path.join(LANE, 'pk_all', 'pk_all.py'); o = os.path.join(self.root, 'obj', '00401500.obj')
        def v(*x): return {p[-1][4]: (p[0], p[2], p[3]) for p in (l.split('\t') for l in self.run_(P, o, '00401500', '--funclet', '--tsv', *x).splitlines() if l[0] != '#') if p[-1][:4] == '??_G'}
        old = v(); self.assertEqual([old[k][0] for k in 'ABCD'], ['NEQ', 'NOADDR', 'NOADDR', 'NOADDR'])                      # without the switch: as before
        new = v('--class-tables'); self.assertEqual(new['A'], old['A']); self.assertEqual(new['B'], ('NEQ', '00401300', 't'))
        self.assertEqual(new['D'], ('EQ', '00401400', 't')); self.assertEqual(new['C'][0], 'NOADDR')
    @unittest.skipUnless(os.environ.get('FABLE_VC71') and os.environ.get('FABLE_ROOT'), 'no compiler')
    def test_the_compiler_writes_the_weak_external(self):
        sys.path[:0] = [PIPE, os.path.join(LANE, 'pk_all')]
        import pk_all as P
        src = os.path.join(self.root, 'c.cpp'); out = os.path.join(self.root, 'c.obj'); open(src, 'w').write(SOURCE)
        p = subprocess.run([sys.executable, os.path.join(LANE, 'c32x', 'fx', 'cc.py'), src, out], capture_output=True, text=True, cwd=os.environ['FABLE_ROOT']); self.assertTrue(os.path.exists(out), p.stdout + p.stderr)
        s, secs, _, rel = P.coff(out); w = {y['name']: s[y['tag']]['name'] for y in s.values() if 'tag' in y}
        self.assertEqual(w['??_EB@@UAEPAXI@Z'], '??_GB@@UAEPAXI@Z'); t = [y for y in s.values() if y['name'] == '??_7B@@6B@'][0]
        self.assertIn('??_EB@@UAEPAXI@Z', [n for _, n, _ in rel(t['sec'])])

if __name__ == '__main__': unittest.main()
