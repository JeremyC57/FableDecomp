#!/usr/bin/env python3
"""strong_doubles.py OBJECTS [--tree DIR] [--out FILE] [ROW ..]: functions that two objects of the link define under one name, where at least one definition is strong.
OBJECTS holds one object per row, <address>.obj. Read-only: it reads the objects and the tree and writes only FILE. No gate step calls it.

A definition is strong when it stands in no COMDAT section or in one of selection 1 (no duplicates); every other COMDAT selection is called pick-any.
The linker answers two strong definitions with LNK2005, and the body of the first object is the one the program gets. Equal bytes in each row do not show that.
The home of a name is the address that self_symbols.tsv or, where that has none, reloc_bindings.tsv gives it. A row that only includes another row's source (Option S) is the same object file as that row: the unit
counts once, and a copy inside the home's own unit is no double. Names with an unnamed namespace carry a hash of the file and are compared as they stand.

Kinds:  strong copy, strong home  |  strong copy, pick-any home  |  pick-any copy, strong home
        strong twice / strong and pick-any, and then 'no home' (no address for the name) or 'home undefined' (the address is known, no object of it defines the name);
        for these the column home_object holds the first strong definition in link order, and body and order are measured against it
Body:   same     size, bytes outside the relocated fields, and every relocation (offset, type, target name, addend) equal; labels and constants inside the object by what they hold
        differs  anything else. It says that the objects differ, not that the behaviour does.
Order:  before / behind: the copy's object against the home's in link_order.txt ('-': one of them is not in it). Line: link_order_first.tsv puts this home first.
With ROW .. only doubles in which one of these rows takes part, as copy or as home, are listed. Exit code 0; 2 when the objects or the tables cannot be read."""
import argparse, collections, glob, os, re, struct, sys
FUNCTION, EXTERNAL, STATIC = 0x20, 2, 3

class Obj:
    def __init__(self, path):
        with open(path, 'rb') as f: b = f.read()
        mach, ns, _, ps, nn, oh, _ = struct.unpack_from('<HHIIIHH', b, 0); st = ps + 18 * nn
        if mach != 0x14c: raise ValueError('no i386 object: ' + path)
        self.sec, self.sym, self.sel = {}, {}, {}; i = 0
        for k in range(1, ns + 1):
            q = 20 + oh + 40 * (k - 1); size, raw, rel = struct.unpack_from('<III', b, q + 16); nr = struct.unpack_from('<H', b, q + 32)[0]
            self.sec[k] = (b[raw:raw + size] if raw else b'\0' * size, [struct.unpack_from('<IIH', b, rel + 10 * j) for j in range(nr)], struct.unpack_from('<I', b, q + 36)[0])
        while i < nn:
            o = ps + 18 * i; x = b[o:o + 8]; n = x.rstrip(b'\0') if x[:4] != b'\0' * 4 else b[st + struct.unpack_from('<I', x, 4)[0]:].split(b'\0', 1)[0]
            v, s, ty, c, ax = struct.unpack_from('<IhHBB', b, o + 8); self.sym[i] = (n.decode('latin1'), v, s, ty, c)
            if c == STATIC and ax and v == 0 and s > 0 and s not in self.sel and n[:1] == b'.': self.sel[s] = b[o + 32]
            i += 1 + ax
    def functions(self):
        """{name: 'strong' or 'pick-any'} of the functions with external linkage"""
        return {n: 'strong' if not self.sec[s][2] & 0x1000 or self.sel.get(s) == 1 else 'pick-any' for n, v, s, ty, c in self.sym.values() if s > 0 and c == EXTERNAL and ty == FUNCTION}
    def data(self, s, v):
        """the bytes of a constant: from v to the next symbol of its section"""
        raw = self.sec[s][0]; return raw[v:min([w for _, w, t, _, _ in self.sym.values() if t == s and w > v] + [len(raw)])]
    def body(self, name):
        """(bytes with the relocated fields blank, [(offset, type, target, addend)]), comparable between two objects"""
        s, v = next((s, v) for n, v, s, ty, c in self.sym.values() if n == name and s > 0 and ty == FUNCTION); raw, rel, _ = self.sec[s]
        end = min([w for n, w, t, ty, _ in self.sym.values() if t == s and ty == FUNCTION and w > v and not n.startswith('$')] + [len(raw)]); d = bytearray(raw[v:end]); out = []
        for o, i, ty in rel:
            if not v <= o < end: continue
            n, w, t, tt, c = self.sym[i]; add = struct.unpack_from('<I', raw, o)[0]; d[o - v:o - v + 4] = b'\0' * 4
            if t == s and c == STATIC and tt != FUNCTION: n = ('inside', w - v)                      # a label of the function
            elif t > 0 and c == STATIC and tt != FUNCTION:                                           # a constant of the file: by its content; one with pointers in it by what they are
                n = ('constant', self.data(t, w), tuple((p - w, x, self.sym[j][0] if self.sym[j][2] <= 0 or self.sym[j][4] == EXTERNAL else (self.sym[j][2] == s, self.sym[j][1]))
                                                        for p, j, x in self.sec[t][1] if w <= p < w + len(self.data(t, w))))
            out.append((o - v, ty, n, add))
        return bytes(d), sorted(out, key=lambda r: r[0])

def included(text):
    """the row source this text includes when it holds nothing else but comments, else '' (as kit/funclet_row.py)"""
    code = [l.strip() for l in text.splitlines() if l.strip() and not l.strip().startswith('//')]
    m = re.fullmatch(r'#[ \t]*include[ \t]*"\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"(?:[ \t]*//.*)?', code[0]) if len(code) == 1 else None
    return m.group(1) if m else ''
def units(tree, rows):
    """row -> the row whose source is compiled for it"""
    inc = {}
    for p in glob.glob(os.path.join(tree, 'rebuild/src/compiled/*/*/*_????????.cpp')):
        a = p[-12:-4]
        if a in rows:
            with open(p, encoding='utf-8', errors='replace') as f: inc[a] = included(f.read())
    def unit(a):
        seen = set()
        while inc.get(a) and a not in seen: seen.add(a); a = inc[a]
        return a
    return {a: unit(a) for a in rows}
def table(path):
    with open(path, encoding='latin1') as f: return [l.rstrip('\r\n').split('\t') for l in f if l.strip() and not l.startswith('#')]

def doubles(objects, tree, only=()):
    """(rows of the report, objects read)"""
    rows = {os.path.basename(p)[:-4].lower(): p for p in glob.glob(os.path.join(glob.escape(objects), '*.obj')) if re.fullmatch(r'[0-9a-fA-F]{8}\.obj', os.path.basename(p))}
    if not rows: raise OSError('no <address>.obj in ' + objects)
    oracles = os.path.join(tree, 'rebuild/oracles'); home = collections.defaultdict(set); bound = collections.defaultdict(set)
    for q in table(os.path.join(oracles, 'self_symbols.tsv'))[1:]:
        for n in {q[1] if len(q) > 1 else '', q[3] if len(q) > 3 else ''} - {''}: home[n].add(q[0].lower())
    for q in table(os.path.join(oracles, 'reloc_bindings.tsv'))[1:]:
        if len(q) > 1 and q[0] not in home: bound[q[0]].add(q[1].lower().replace('0x', '').zfill(8))
    first = {(q[0].lower(), q[1].lower()) for q in table(os.path.join(oracles, 'link_order_first.tsv')) if len(q) > 1}
    place = {q[0].strip().lower(): i for i, q in enumerate(table(os.path.join(oracles, 'link_order.txt')))}
    unit = units(tree, rows); files = {}; defs = collections.defaultdict(dict); members = collections.defaultdict(set)
    for a, u in unit.items(): members[u].add(a); files.setdefault(u, rows.get(u) or rows[a])
    for u, p in sorted(files.items()):
        for n, k in Obj(p).functions().items(): defs[n][u] = k
    where = lambda u: min((place[a] for a in members[u] if a in place), default=None); memo = {}; out = []; only = {a.lower().replace('0x', '').zfill(8) for a in only}
    def body(u, n):
        if u not in memo:
            if len(memo) > 200: memo.clear()
            memo[u] = Obj(files[u])
        return memo[u].body(n)
    for n, at in sorted(defs.items()):
        if len(at) < 2 or 'strong' not in at.values(): continue
        homes = sorted(home.get(n) or bound.get(n, ())); known = sorted(h for h in homes if unit.get(h) in at); hu = {unit[h] for h in known}
        if known: pairs = [(known[0], unit[known[0]], u) for u in sorted(at) if u not in hu and 'strong' in (at[u], at[unit[known[0]]])]
        else: s = sorted((u for u in at if at[u] == 'strong'), key=lambda u: (where(u) is None, where(u) or 0, u)); pairs = [('', s[0], u) for u in sorted(at) if u != s[0]]
        for h, x, u in pairs:
            if only and not only & (members[x] | members[u]): continue
            kind = '%s copy, %s home' % (at[u], at[x]) if h else ('strong twice' if at[u] == 'strong' else 'strong and pick-any') + (', home undefined' if homes else ', no home')
            i, j = where(u), where(x); order = '-' if i is None or j is None else 'before' if i < j else 'behind'
            line = 'line' if any((m, c) in first for m in members[x] for c in members[u]) else '-'
            out.append((kind, 'same' if body(x, n) == body(u, n) else 'differs', order, line, h or '/'.join(homes) or '-', x, u, n))
    return out, len(files)

def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); ap.add_argument('objects'); ap.add_argument('rows', nargs='*')
    ap.add_argument('--tree', default=os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../../../..'))); ap.add_argument('--out')
    a = ap.parse_args(argv)
    try: out, n = doubles(a.objects, a.tree, a.rows)
    except (OSError, ValueError, struct.error) as e: print('strong_doubles:', e, file=sys.stderr); return 2
    text = ''.join('\t'.join(r) + '\n' for r in [('kind', 'body', 'order', 'first', 'home', 'home_object', 'copy_in', 'symbol')] + out)
    if a.out:
        with open(a.out, 'w', encoding='latin1', newline='\n') as f: f.write(text)
    else: sys.stdout.write(text)
    for k, c in sorted(collections.Counter(r[:4] for r in out).items()): print('%6d  %s' % (c, ' | '.join(k)), file=sys.stderr)
    print('strong_doubles: %d objects, %d doubles' % (n, len(out)), file=sys.stderr); return 0
if __name__ == '__main__': sys.exit(main())
