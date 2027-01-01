#!/usr/bin/env python3
"""test_lmap_static.py: kit/lmap.py, two cases of a static function that moves into the file of its caller:
  S  the `$L` labels of a section whose only function is a static one are mapped although the section's number changes (0x00CB2F80)
  T  the `$T` label of a __try table in a data section is mapped by the code field that holds its address, and only when both tables are the same (0x00CB4340)
Synthetic COFF objects; no compiler. Run: python3 test_lmap_static.py [-v]"""
import atexit, os, shutil, struct, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__))
KT = os.environ.get('LMAP_KIT') or next(d for d in (os.path.join(os.path.dirname(HERE), 'coordinator', 'kit'), HERE) if os.path.exists(os.path.join(d, 'lmap.py')))
sys.dont_write_bytecode = True; sys.path.insert(0, KT)
if os.environ.get('LMAP_COORD'): sys.path.insert(0, os.environ['LMAP_COORD'])
import lmap as LM   # noqa: E402
TMP = tempfile.mkdtemp(prefix='lmap_static_test_'); atexit.register(shutil.rmtree, TMP, True)
F, G, H, CODE, DATA = '?Draw@@YIXXZ', '?Other@@YIXXZ', '?Third@@YIXXZ', 0x60501020, 0x40401040

def obj(name, sections):
    """sections = [(characteristics, bytes, [(symbol, value, storage class, type)], [(offset, target)], section it follows or None)]"""
    syms, strtab, index, n = [], bytearray(b'\0\0\0\0'), {}, 0
    def nm(s):
        b = s.encode('latin1')
        if len(b) <= 8: return b.ljust(8, b'\0')
        o = len(strtab); strtab.extend(b + b'\0'); return b'\0\0\0\0' + struct.pack('<I', o)
    for i, (ch, raw, ss, rel, follows) in enumerate(sections, 1):
        aux = struct.pack('<IHHIHBB', len(raw), 0, 0, 0, follows or 0, 5 if follows else 1, 0).ljust(18, b'\0')
        syms.append(nm('.sec') + struct.pack('<IhHBB', 0, i, 0, 3, 1) + aux); n += 2
        for s, v, cls, typ in ss: index[s] = n; syms.append(nm(s) + struct.pack('<IhHBB', v, i, typ, cls, 0)); n += 1
    body, heads, at = b'', b'', 20 + 40 * len(sections)
    for ch, raw, ss, rel, follows in sections:
        r = b''.join(struct.pack('<IIH', o, index[t], 6) for o, t in rel); p = at + len(body)
        heads += (b'.text' if ch & 0x20 else b'.rdata').ljust(8, b'\0') + struct.pack('<IIIIIIHHI', 0, 0, len(raw), p, p + len(raw), 0, len(rel), 0, ch); body += raw + r
    strtab[0:4] = struct.pack('<I', len(strtab)); p = os.path.join(TMP, name)
    open(p, 'wb').write(struct.pack('<HHIIIHH', 0x14c, len(sections), 0, at + len(body), n, 0, 0) + heads + body + b''.join(syms) + bytes(strtab))
    return p

def fn(name, labels, cls=3, rel=()): return (CODE, b'\x90' * 32, [(name, 0, cls, 0x20)] + [(l, v, 3, 0) for l, v in labels], list(rel), None)
def table(t, a, b, raw=b'\xff\xff\xff\xff' + b'\0' * 8, follows=None): return (DATA, raw, [(t, 0, 3, 0)], [(4, a), (8, b)], follows)

class Static(unittest.TestCase):
    def check(self, head, new, pairs, tables=False):
        i = self.id().rsplit('.', 1)[1]; self.assertEqual(sorted(LM.lmap(obj(i + 'h.obj', head), obj(i + 'n.obj', new), None, tables)), sorted(pairs))
    def test_static_in_another_section(self):
        self.check([fn(F, [('$L1', 16)])], [fn(G, [], 2), fn(F, [('$L9', 16)])], [('$L1', '$L9')])
    def test_external_becomes_static(self):
        self.check([fn(F, [('$L1', 16)], 2)], [fn(G, [], 2), fn(F, [('$L9', 16)])], [('$L1', '$L9')])
    def test_another_static_function(self):
        self.check([fn(F, [('$L1', 16)])], [fn(G, [('$L9', 16)])], [])
    def test_another_place(self):
        self.check([fn(F, [('$L1', 16)])], [fn(G, [], 2), fn(F, [('$L9', 20)])], [])
    def test_two_static_functions_in_one_section(self):   # no name stands for the section: by number, as before
        two = lambda l: (CODE, b'\x90' * 32, [(F, 0, 3, 0x20), (G, 0, 3, 0x20), (l, 16, 3, 0)], [], None)
        self.check([two('$L1')], [fn(H, [], 2), two('$L9')], [])
    def test_label_of_function_type_is_no_function(self):   # an EH funclet's label: the section belongs to the function it follows
        fl = lambda l, k: (CODE, b'\x90' * 32, [(l, 0, 3, 0x20)], [], k)
        self.check([fn(F, [], 2), fl('$L1', 1)], [fn(G, [], 2), fn(F, [], 2), fl('$L9', 2)], [('$L1', '$L9')])
    def pair(self, new_table, field=6, follows=True):
        h = [fn(F, [('$L1', 16), ('$L2', 20)], 2, [(6, '$T3')]), table('$T3', '$L1', '$L2', follows=1 if follows else None)]
        return h, [fn(G, [], 2), fn(F, [('$L7', 16), ('$L8', 20)], 2, [(field, '$T9')]), new_table]
    L = [('$L1', '$L7'), ('$L2', '$L8')]
    def test_try_table(self):
        self.check(*self.pair(table('$T9', '$L7', '$L8', follows=2)), self.L + [('$T3', '$T9')])
        self.check(*self.pair(table('$T9', '$L7', '$L8', follows=2)), self.L + [('$T3', '$T9')], True)
    def test_try_table_in_a_plain_section(self):
        self.check(*self.pair(table('$T9', '$L7', '$L8'), follows=False), self.L + [('$T3', '$T9')])
    def test_try_table_with_other_bytes(self):
        self.check(*self.pair(table('$T9', '$L7', '$L8', b'\xfe\xff\xff\xff' + b'\0' * 8, 2)), self.L)
    def test_try_table_with_filter_and_handler_exchanged(self):
        self.check(*self.pair(table('$T9', '$L8', '$L7', follows=2)), self.L)
    def test_try_table_longer(self):
        self.check(*self.pair(table('$T9', '$L7', '$L8', b'\xff\xff\xff\xff' + b'\0' * 12, 2)), self.L)
    def test_try_table_at_another_field(self):
        self.check(*self.pair(table('$T9', '$L7', '$L8', follows=2), field=10), self.L)
    def test_one_label_used_twice_with_two_tables(self):
        h, n = self.pair(table('$T9', '$L7', '$L8', follows=2)); h[0][3].append((24, '$T3')); n[1][3].append((24, '$T10')); n.append(table('$T10', '$L7', '$L8', follows=2))
        self.check(h, n, self.L)

if __name__ == '__main__':
    unittest.main()
