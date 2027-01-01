#!/usr/bin/env python3
"""test_strong_doubles.py: strong_doubles.py finds a planted double of each kind and is silent on a clean pair. The object files and the small tree are written
by this test; no game file is read, nothing here comes from Fable.exe. Run: python3 test_strong_doubles.py"""
import contextlib, io, os, struct, sys, tempfile, unittest
sys.dont_write_bytecode = True; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import strong_doubles as SD   # noqa: E402
F, G = '?Home@@YIXXZ', '?Own@@YIXXZ'
NONE, ONE, ANY = 0, 1, 2     # no COMDAT, selection 1 (no duplicates), selection 2 (any)

def obj(path, functions):
    """functions = [(name, tag byte, called name, COMDAT selection, storage class)]; each has a section: push <own constant>; call <name>; ret <tag>"""
    syms, strs, index, secs, n = [], bytearray(b'\0' * 4), {}, [], 0
    def sym(s, v, sec, typ, cls, aux=b''):
        nonlocal n
        b = s.encode(); q = b.ljust(8, b'\0') if len(b) <= 8 else b'\0' * 4 + struct.pack('<I', len(strs))
        if len(b) > 8: strs.extend(b + b'\0')
        index.setdefault(s, n); syms.append(q + struct.pack('<IhHBB', v, sec, typ, cls, len(aux) // 18) + aux); n += 1 + len(aux) // 18
    for k, (name, tag, to, sel, cls) in enumerate(functions):
        secs.append((b'.rdata', 0x40000040, b'text%d\0' % tag, [])); sym('.rdata', 0, len(secs), 0, 3, bytes(18)); sym('$SG%d' % (len(path) + 7 * k), 0, len(secs), 0, 3); const = '$SG%d' % (len(path) + 7 * k)
        secs.append((b'.text', 0x60000020 | (0x1000 if sel else 0), b'\x68\0\0\0\0\xe8\0\0\0\0\xc2' + bytes([tag, 0]), [(1, const, 6), (6, to, 20)]))
        sym('.text', 0, len(secs), 0, 3, struct.pack('<IHHIHB3x', 13, 2, 0, 0, 0, sel)); sym(name, 0, len(secs), 0x20, cls)
    for _, _, _, rel in secs:
        for _, t, _ in rel:
            if t not in index: sym(t, 0, 0, 0x20, 2)
    at = 20 + 40 * len(secs); head = body = b''
    for name, ch, raw, rel in secs:
        p = at + len(body); head += name.ljust(8, b'\0') + struct.pack('<IIIIIIHHI', 0, 0, len(raw), p, p + len(raw), 0, len(rel), 0, ch)
        body += raw + b''.join(struct.pack('<IIH', o, index[t], ty) for o, t, ty in rel)
    strs[0:4] = struct.pack('<I', len(strs))
    with open(path, 'wb') as f: f.write(struct.pack('<HHIIIHH', 0x14c, len(secs), 0, at + len(body), n, 0, 0) + head + body + b''.join(syms) + bytes(strs))

class Doubles(unittest.TestCase):
    HOME, COPY = '00401000', '00402000'
    def setUp(self):
        t = tempfile.TemporaryDirectory(prefix='strong_doubles_test_'); self.addCleanup(t.cleanup); self.tree = t.name; self.objs = os.path.join(t.name, 'obj')
        os.makedirs(self.objs); os.makedirs(os.path.join(t.name, 'rebuild/oracles')); os.makedirs(os.path.join(t.name, 'rebuild/src/compiled/00/40'))
        self.oracle('self_symbols.tsv', 'address\tsymbol\tstatus\tleaf_given\n%s\t%s\tMATCH\t\n%s\t%s\tMATCH\t\n' % (self.HOME, F, self.COPY, G)); self.oracle('reloc_bindings.tsv', 'symbol\ttarget\taddress\n')
        self.oracle('link_order.txt', self.HOME + '\n' + self.COPY + '\n'); self.oracle('link_order_first.tsv', 'row_object\tmust_stand_before\tfunction\n')
        for a in (self.HOME, self.COPY): self.source(a, 'int x;\n')
    def write(self, path, text):
        with open(os.path.join(self.tree, path), 'w') as f: f.write(text)
    def oracle(self, name, text): self.write('rebuild/oracles/' + name, text)
    def source(self, a, text): self.write('rebuild/src/compiled/00/40/Row_%s.cpp' % a, text)
    def run_(self, home_sel=ONE, copy=ONE, tag=4, to='?Other@@YIXXZ', cls=2, only=()):
        obj(os.path.join(self.objs, self.HOME + '.obj'), [(F, 4, '?Other@@YIXXZ', home_sel, 2)])
        obj(os.path.join(self.objs, self.COPY + '.obj'), [(G, 8, F, ONE, 2)] + ([(F, tag, to, copy, cls)] if copy is not None else []))
        return SD.doubles(self.objs, self.tree, only)[0]
    def one(self, kind, body, order='behind', line='-', home=HOME, **k):
        self.assertEqual(self.run_(**k), [(kind, body, order, line, home, self.HOME, self.COPY, F)])
    def test_clean_pair(self): self.assertEqual(self.run_(copy=None), [])
    def test_two_pick_any(self): self.assertEqual(self.run_(ANY, ANY, tag=12), [])
    def test_static_copy(self): self.assertEqual(self.run_(cls=3, tag=12), [])
    def test_strong_and_strong(self): self.one('strong copy, strong home', 'differs', tag=12)
    def test_same_body(self): self.one('strong copy, strong home', 'same')                  # the two constants have other names and the same text
    def test_other_call_target(self): self.one('strong copy, strong home', 'differs', to='?Third@@YIXXZ')
    def test_without_comdat(self): self.one('strong copy, strong home', 'same', copy=NONE)
    def test_strong_copy_of_a_pick_any_home(self): self.one('strong copy, pick-any home', 'differs', home_sel=ANY, tag=12)
    def test_pick_any_copy_of_a_strong_home(self): self.one('pick-any copy, strong home', 'differs', copy=ANY, tag=12)
    def test_copy_before_its_home(self): self.oracle('link_order.txt', self.COPY + '\n' + self.HOME + '\n'); self.one('strong copy, strong home', 'same', 'before')
    def test_line_in_the_first_list(self):
        self.oracle('link_order_first.tsv', 'row_object\tmust_stand_before\tfunction\n%s\t%s\t%s\n' % (self.HOME, self.COPY, F)); self.one('strong copy, strong home', 'same', 'behind', 'line')
    def test_thin_row_is_its_unit(self): self.source(self.COPY, '// Option S thin row\n#include "../src/compiled/00/40/Row_%s.cpp"\n' % self.HOME); self.assertEqual(self.run_(tag=12), [])
    def test_home_by_reloc_bindings(self):
        self.oracle('self_symbols.tsv', 'address\tsymbol\n'); self.oracle('reloc_bindings.tsv', 'symbol\ttarget\taddress\n%s\t%s\t00409000\n' % (F, self.HOME)); self.one('strong copy, strong home', 'same')
    def test_no_home(self): self.oracle('self_symbols.tsv', 'address\tsymbol\n'); self.one('strong twice, no home', 'differs', home='-', tag=12)
    def test_home_undefined(self): self.oracle('self_symbols.tsv', 'address\tsymbol\n00403000\t%s\n' % F); self.one('strong twice, home undefined', 'differs', home='00403000', tag=12)
    def test_rows_given(self): self.assertEqual(self.run_(only=['0x00409000']), []); self.assertEqual(len(self.run_(only=['0x' + self.COPY])), 1)
    def test_bad_input(self):
        with contextlib.redirect_stderr(io.StringIO()): self.assertEqual(SD.main([self.objs, '--tree', self.tree]), 2)
    def test_command_line(self):
        self.run_(tag=12); out = os.path.join(self.tree, 'out.tsv')
        with contextlib.redirect_stderr(io.StringIO()) as e: self.assertEqual(SD.main([self.objs, '--tree', self.tree, '--out', out]), 0)
        with open(out) as f: self.assertEqual(f.read().splitlines(), ['kind\tbody\torder\tfirst\thome\thome_object\tcopy_in\tsymbol', '\t'.join(('strong copy, strong home', 'differs', 'behind', '-', self.HOME, self.HOME, self.COPY, F))])
        self.assertIn('2 objects, 1 doubles', e.getvalue())
if __name__ == '__main__': unittest.main()
