#!/usr/bin/env python3
"""leafeq.py --eh --funclet HEX [--parent KIT ADDRESS] [--site ROW EXE HEAD_BINDINGS NEW_BINDINGS] [--data-addend PAIRS BINDINGS] <head.obj> <new.obj> <head_leaf> <new_leaf> [RENAME.tsv] : the proof of an EH funclet row whose parent function moves into
a unit with other functions, so that the whole-object comparison does not apply (land_check step 7d; funclet_row.py says which rows may use it).
The leaf is the parent function. The funclet's bytes stand in a .text$x section tied to it, which the plain leafeq does not read. Compared, HEAD
against new, under the map (whole names, applied at once, ?A0x hashes normalised as in objeq_rename):
  - the leaf's section and its COMDAT selection. Strong against pick-any is a FAIL in both directions, with one exception: HOME_CHANGE.tsv of the
    kit states exactly the measured change, NODUPLICATES to ANY, for a parent in rows.txt (home_change.py names the rows that may). It prints `LEAFEQ_EH HOME_CHANGE ...` before PASS;
  - every section tied to it, read from the section definition records (selection 5 and the number given there), never from names or places;
    .debug$* is left out, as in objeq_rename. There has to be a .text$x among them, and the same number of tied sections in both objects;
  - of each section: name, size, characteristics (so the alignment too, no accepts), raw bytes, relocations (offset, type, target);
  - a `$L` / `$T` label is its place (section, offset), not its number. When it stands in a section outside the group, that section is compared too;
  - the symbols defined in the compared sections, by name, storage class and place, and the .sxdata entries that name one of them;
  - the funclet of the row: a label at offset HEX of a compared .text$x, in both objects.
The map is RENAME.tsv (the row's own LEAFEQ.tsv lines) together with the parent's lines in the kit's LEAFEQ.tsv: --parent names the kit directory and the
parent's address. Two different new names for one old name are a FAIL, and so is a renamed name that neither gives; it is named in the output.
`__ehhandler$<leaf>` follows the leaf's rename. Every map line used is printed, and the number of other functions in both objects: this proof says
nothing about those. --site (after --parent): one relocation in the parent's funclets may differ from the map where the kit's LEAFEQ_SITE.tsv says so
(leafeq_site.py); ROW is the funclet row, the two tables are reloc_bindings.tsv at HEAD and after the kit. --data-addend (after --parent and --site): a parent whose
data relocations change name and addend together is compared by the plain leafeq --data-addend (its own LEAFEQ.tsv line, R-B2-1). Its section is compared here
again, so the same accept holds here, by the same rule, for the parent's own section and only when LEAFEQ.tsv has the parent's line; never in a funclet or a
table. The parent's own step 7d run has to pass in the same gate (a parent that fails stops the gate). Each accept prints a `LEAFEQ_DATA_ADDEND` line, so the gate asks for the unchanged step-4 grade. No other option of the plain leafeq goes with --eh. PASS / FAIL on the last line, no bytes printed."""
import os, struct, sys
import home_change as HC
from objeq_rename import coff, N
LABEL = ('$L', '$T')
def defs(path):
    """section number -> (selection, associated number) from the section definition records"""
    d = open(path, 'rb').read(); _, _, _, psym, nsym, _, _ = struct.unpack_from('<HHIIIHH', d, 0); out = {}; i = 0
    while i < nsym:
        o = psym + 18 * i; val, sec, _, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
        if cls == 3 and naux == 1 and sec > 0 and val == 0: num, sel = struct.unpack_from('<HB', d, o + 30); out.setdefault(sec, (sel, num))
        i += 1 + naux
    return out
def rename_map(path, parent, hl, nl):
    """({old: new}, errors): the map file's lines, the parent's (kit directory, address) and the leaf pair; a per-offset `__real@` line (a third column) is no rename"""
    L = [l.split('\t') for l in open(path, encoding='utf-8', errors='replace').read().splitlines()] if path else []
    if parent and os.path.exists(os.path.join(parent[0], 'LEAFEQ.tsv')):
        for q in (l.split('\t') for l in open(os.path.join(parent[0], 'LEAFEQ.tsv'), encoding='utf-8').read().splitlines()):
            if q[0] == parent[1] and len(q) > 2: L += [q[1:3], q[3:]]
    m, bad = {hl: nl}, []
    for q in L:
        if len(q) < 2 or not q[0] or q[0] == 'old' or q[0].startswith(LABEL) or len(q) > 2 and q[2] and q[0].startswith('__real@'): continue
        o, w = N(q[0]), N(q[1])
        if m.setdefault(o, w) != w: bad.append('two new names for %s: %s and %s' % (o, m[o], w))
    m.setdefault('__ehhandler$' + hl, '__ehhandler$' + nl); return m, bad
def data_addend(kit, files, x, y):
    """accept the changed data addends of the parent's own section x (HEAD, names mapped) against y (new): (raw of HEAD, raw of new, relocations of HEAD,
    printed lines), or None. The rule is leafeq.py's: the pair stands in PAIRS.tsv, DIR32 / DIR32NB at one offset, one retail address for each name and one
    retail byte for name + addend, and nothing else differs."""
    f = os.path.join(kit[0], 'LEAFEQ.tsv')
    if not os.path.exists(f) or kit[1] not in [l.split('\t')[0] for l in open(f, encoding='utf-8').read().splitlines()[1:]]: return None
    pairs = {(N(q[0]), N(q[1])) for q in (l.split('\t') for l in open(files[0], encoding='utf-8').read().splitlines()) if len(q) > 1 and q[0] != 'old' and not q[0].startswith('#')}
    tgt = {}
    for q in (l.split('\t') for l in open(files[1], encoding='utf-8', errors='replace').read().splitlines()[1:]):
        if len(q) > 1 and q[0] != 'symbol': tgt.setdefault(N(q[0]), set()).add(int(q[1], 16))
    if len(x[4]) != len(y[4]) or x[:3] != y[:3]: return None
    a, b, rel, out = bytearray(x[3]), bytearray(y[3]), [], []
    for (o, t, p), (o2, t2, q) in zip(x[4], y[4]):
        if (o, t, p) == (o2, t2, q): rel.append((o, t, p)); continue
        if o != o2 or t != t2 or t not in (6, 7) or (p, q) not in pairs or len(tgt.get(p, ())) != 1 or len(tgt.get(q, ())) != 1: return None
        ra, rb = min(tgt[p]), min(tgt[q]); u, v = (int.from_bytes(z[o:o + 4], 'little', signed=True) for z in (a, b))
        if ra + u != rb + v: return None
        out.append('LEAFEQ_DATA_ADDEND +0x%x %s 0x%08X+%d == %s 0x%08X+%d = 0x%08X' % (o, p, ra, u, q, rb, v, ra + u)); a[o:o + 4] = b[o:o + 4] = bytes(4); rel.append((o, t, q))
    return (bytes(a), bytes(b), rel, out) if out and a == b else None
class Side:
    def __init__(self, path, leaf, m, used):
        self.bad = []; self.m = m; self.used = used; secs, syms = coff(path); self.secs, self.syms = secs, syms; df = defs(path)
        d = [y for y in syms.values() if N(y['name']) == leaf and y['sec'] > 0]
        if len(d) != 1: self.bad.append('%d definitions of the leaf %s' % (len(d), leaf[:100])); self.ks = []; return
        k0 = d[0]['sec']; comdat = lambda k: secs[k - 1]['ch'] & 0x1000
        self.tied = [k for k in sorted(df) if df[k] == (5, k0) and comdat(k) and not secs[k - 1]['name'].startswith('.debug')]
        self.ks = [k0] + self.tied; self.sel = df[k0][0] if k0 in df and comdat(k0) else 0; self.leafplace = d[0]['value']
        if not any(secs[k - 1]['name'] == '.text$x' for k in self.tied): self.bad.append('no .text$x tied to the leaf')
        self.body = []; i = 0
        while i < len(self.ks):   # grows while a label names a section outside the group
            s = secs[self.ks[i] - 1]; self.body.append((s['name'], s['size'], s['ch'], s['raw'], [(o, t, self.target(syms[j])) for o, j, t in s['rel']])); i += 1
        # the symbols the compared sections define, without the section symbols
        self.symbols = sorted((self.name(y) if not y['name'].startswith(LABEL) else 'label', y['cls'], self.place(y)) for y in syms.values()
                              if y['sec'] in self.ks and not (y['cls'] == 3 and y['name'].startswith('.')))
        self.handlers = sorted((self.name(y), self.place(y)) for s in secs if s['name'] == '.sxdata' for (k,) in struct.iter_unpack('<I', s['raw'][:len(s['raw']) // 4 * 4])
                               for y in [syms.get(k)] if y and y['sec'] in self.ks)
        self.others = sum(1 for y in syms.values() if y['typ'] == 0x20 and y['sec'] > 0 and y['sec'] not in self.ks and not y['name'].startswith('__ehhandler$'))
    def name(self, y):
        n = N(y['name'])
        if n in self.m: self.used.add(n); return self.m[n]
        return n
    def place(self, y): return 'section %d +0x%x' % (self.ks.index(y['sec']), y['value'])
    def target(self, y):
        if not y['name'].startswith(LABEL): return self.name(y)
        if y['sec'] < 1: self.bad.append('label %s has no section' % y['name']); return 'label without a section'
        if y['sec'] not in self.ks: self.ks.append(y['sec'])
        return self.place(y)
    def funclet(self, off):
        """the labels at the funclet's offset in the compared .text$x sections"""
        xs = [k for k in self.tied if self.secs[k - 1]['name'] == '.text$x'] if self.ks else []
        return sorted((self.ks.index(y['sec']), y['name']) for y in self.syms.values() if y['sec'] in xs and y['value'] == off and y['name'].startswith(LABEL))
def main(argv):
    kit = argv[4:6] if argv[3:4] == ['--parent'] else None
    if kit: argv = argv[:3] + argv[6:]
    site = argv[4:8] if kit and argv[3:4] == ['--site'] else None
    if site: argv = argv[:3] + argv[8:]
    adds = argv[4:6] if kit and argv[3:4] == ['--data-addend'] else None
    if adds: argv = argv[:3] + argv[6:]
    if len(argv) not in (7, 8) or argv[0] != '--eh' or argv[1] != '--funclet' or any(x.startswith('--') for x in argv[3:]): print(__doc__); return 2
    off = int(argv[2], 16); h, n, hl, nl = argv[3], argv[4], N(argv[5]), N(argv[6]); used = set()
    m, bad = rename_map(argv[7] if len(argv) == 8 else '', kit, hl, nl); a, b = Side(h, hl, m, used), Side(n, nl, {}, set()); bad += ['HEAD: ' + x for x in a.bad] + ['new: ' + x for x in b.bad]
    if a.ks and b.ks:
        if a.sel != b.sel:
            hc, why = HC.accept(kit[0], kit[1], a.sel, b.sel) if kit else ('', 'no --parent')
            if hc: print('LEAFEQ_EH ' + hc)
            else: bad.append('COMDAT selection of the leaf: %s v %s (%s)' % (HC.name(a.sel), HC.name(b.sel), why))
        if a.leafplace != b.leafplace: bad.append('place of the leaf in its section: 0x%x v 0x%x' % (a.leafplace, b.leafplace))
        if site:   # LEAFEQ_SITE.tsv: from here on the accepted relocation of HEAD has the new name
            from leafeq_site import sites
            ok, out, w = sites(kit[0], *site, a, b, off, m); bad += w
            for x in out: print(x)
            for k, o in ok: a.body[k][4][:] = [(o_, t, ok[k, o] if o_ == o else p) for o_, t, p in a.body[k][4]]
        r = data_addend(kit, adds, a.body[0], b.body[0]) if adds else None
        if r:   # the parent's own section only
            a.body[0], b.body[0] = a.body[0][:3] + (r[0], r[2]), b.body[0][:3] + (r[1], b.body[0][4])
            for x in r[3]: print(x)
        if len(a.tied) != len(b.tied): bad.append('tied sections: %d v %d' % (len(a.tied), len(b.tied)))
        elif len(a.ks) != len(b.ks): bad.append('sections a label names outside the group: %d v %d' % (len(a.ks) - len(a.tied) - 1, len(b.ks) - len(b.tied) - 1))
        for i, (x, y) in enumerate(zip(a.body, b.body)):
            for w, j in (('name', 0), ('size', 1), ('characteristics', 2), ('bytes', 3)):
                if x[j] != y[j]: bad.append('section %d (%s): %s differ%s' % (i, x[0], w, '' if w == 'bytes' else ': %s v %s' % (x[j], y[j])))
            for (o, t, p), (o2, t2, q) in zip(x[4], y[4]):
                if (o, t) == (o2, t2) and p != q and not p.startswith('section ') and not q.startswith('section ') and p not in m.values():
                    bad.append('no map line gives %s, which is %s in the new object (section %d, %s +0x%x): a rename needs a line in LEAFEQ.tsv of the row or of its parent' % (p, q, i, x[0], o))
            if x[4] != y[4]: bad.append('section %d (%s): relocations differ (%d v %d): %s' % (i, x[0], len(x[4]), len(y[4]), [(p, q) for p, q in zip(x[4], y[4]) if p != q][:4]))
        for w, x, y in (('symbols', a.symbols, b.symbols), ('.sxdata entries', a.handlers, b.handlers)):
            if x != y: bad.append('%s of the compared sections differ: %s v %s' % (w, [p for p in x if p not in y][:4], [q for q in y if q not in x][:4]))
        fa, fb = a.funclet(off), b.funclet(off)
        if len(fa) != 1 or len(fb) != 1 or fa[0][0] != fb[0][0]: bad.append('funclet at +0x%x of the leaf\'s .text$x: labels %s in HEAD, %s in new' % (off, fa, fb))
        else: print('LEAFEQ_EH funclet: label %s in HEAD, %s in new, at section %d (.text$x) +0x%x' % (fa[0][1], fb[0][1], fa[0][0], off))
        for x in sorted(used): print('LEAFEQ_EH map line used: %s -> %s' % (x, m[x]))
        print('LEAFEQ_EH other functions in the objects, not compared: %d in HEAD, %d in new' % (a.others, b.others))
    for x in bad: print(x)
    s = a.body if a.ks else []
    print('LEAFEQ', 'FAIL' if bad else 'PASS', '(--eh: leaf %d bytes, %d tied and %d named sections, %d bytes, %d relocations, %d map lines used)'
          % (s[0][1] if s else 0, len(a.tied) if s else 0, len(a.ks) - len(a.tied) - 1 if s else 0, sum(x[1] for x in s[1:]), sum(len(x[4]) for x in s), len(used)))
    return 1 if bad else 0
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
