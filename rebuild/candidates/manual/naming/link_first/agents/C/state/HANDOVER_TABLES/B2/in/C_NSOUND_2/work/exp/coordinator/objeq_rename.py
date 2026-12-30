#!/usr/bin/env python3
"""objeq_rename.py <head.obj> <new.obj> [RENAME.tsv] : compare-under-new-name (RULINGS A4.3, GOTCHAS R11 "equal bytes and relocations
under a rename"). RENAME.tsv columns: old_symbol new_symbol [anything]; a header line starting with `old` is skipped. The map is applied
SIMULTANEOUSLY (a swap A<->B is one map), and only to whole symbol names, never to substrings.

PASS (exit 0) only when, with the map applied to the HEAD object's names:
  1. the two symbol tables hold the same multiset of (name, storage class, defined-or-undefined, section name and place, value) for every
     symbol but the `.file` / debug / section-name entries;
  2. every section that is not debug (.debug$*, .drectve kept) has the same name, characteristics, raw bytes and size; a .sxdata section
     (the safe SEH handlers: 4-byte symbol table indices, no relocations) is compared by the symbols it names, since an index moves when
     the compiler numbers its symbols differently (0x012167D0) and says nothing by itself;
  3. every relocation of those sections is equal: (offset, type, target symbol name after the map);
  4. every map line is used: `old` is a symbol of the HEAD object and `new` one of the new object (an unused line is a stale map).
Anonymous-namespace hashes (?A0x<8 hex>) are normalised on both sides (they hash the build path; compile both objects at one path
anyway: GOTCHAS coordinator 2026-11-23). Prints one line per finding and a final OBJEQ_RENAME PASS / FAIL line. No bytes printed."""
import sys, os, re, struct

AN = re.compile(r"\?A0x[0-9a-f]{8}")
def N(s): return AN.sub("?A0x", s)

def coff(path):
    d = open(path, 'rb').read()
    mach, nsec, _, psym, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0)
    strtab = psym + 18 * nsym
    def name8(b):
        if b[:4] == b'\0\0\0\0':
            o = struct.unpack_from('<I', b, 4)[0]; e = d.index(b'\0', strtab + o); return d[strtab + o:e].decode('latin1')
        return b.rstrip(b'\0').decode('latin1')
    secs = []
    for i in range(nsec):
        o = 20 + opt + 40 * i; nm = d[o:o + 8]
        vsz, va, rsz, rptr, preloc, plin, nrel, nlin, ch = struct.unpack_from('<IIIIIIHHI', d, o + 8)
        nm = nm.rstrip(b'\0').decode('latin1')   # a long name stays `/<offset>`, compared as is on both sides
        raw = d[rptr:rptr + rsz] if rptr else b''
        rel = [struct.unpack_from('<IIH', d, preloc + 10 * k) for k in range(nrel)]
        secs.append(dict(name=nm, ch=ch, raw=raw, size=rsz, rel=rel))
    syms = {}; i = 0
    while i < nsym:
        o = psym + 18 * i; val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
        syms[i] = dict(name=name8(d[o:o + 8]), value=val, sec=sec, cls=cls, typ=typ, naux=naux); i += 1 + naux
    return secs, syms

def load_map(p):
    m = {}
    if p and os.path.exists(p):
        for l in open(p).read().splitlines():
            q = l.split('\t')
            if len(q) < 2 or not q[0] or q[0].startswith('old'): continue
            m[N(q[0])] = N(q[1])
    return m

def main(h, n, mp):
    m = load_map(mp); bad = []
    hs, hy = coff(h); ns, ny = coff(n)
    def keep(s): return not s['name'].startswith('.') and s['cls'] not in (103,) and s['name'] != '@comp.id' and s['name'] != '@feat.00'
    # A symbol's section is its name and its place among the compared sections: many functions sit in `.text` and every EH table in `.xdata$x`, so the name
    # alone would accept two such symbols that changed places (found 2026-12-22 by a negative test on swapped $T tables).
    def places(secs):
        out, k = {}, 0
        for i, s in enumerate(secs, 1):
            if s['name'].startswith('.debug'): out[i] = s['name']
            else: out[i] = f"{s['name']}#{k}"; k += 1
        return out
    def secname(pl, k): return pl.get(k, 'UND' if k == 0 else str(k))
    def tab(secs, syms, mapped):
        out, pl = [], places(secs)
        for s in syms.values():
            if not keep(s): continue
            nm = N(s['name']); nm = m.get(nm, nm) if mapped else nm
            out.append((nm, s['cls'], 'def' if s['sec'] > 0 else ('und' if s['sec'] == 0 else 'abs'), secname(pl, s['sec']), s['value'] if s['sec'] > 0 else 0))
        return sorted(out)
    th, tn = tab(hs, hy, True), tab(ns, ny, False)
    if th != tn:
        a, b = set(th), set(tn)
        bad += [f'SYMBOL only in HEAD (mapped): {x[0][:100]} {x[2]}' for x in sorted(a - b)][:10] + [f'SYMBOL only in new: {x[0][:100]} {x[2]}' for x in sorted(b - a)][:10]
    hnames = {N(s['name']) for s in hy.values()}; nnames = {N(s['name']) for s in ny.values()}
    for o, w in m.items():
        if o not in hnames: bad.append(f'MAP unused: {o[:100]} is no symbol of the HEAD object')
        if w not in nnames: bad.append(f'MAP unused: {w[:100]} is no symbol of the new object')
    def handlers(s, secs, syms, mapped):
        # .sxdata as the symbols it names: (name after the map, storage class, section place, value); an index that is no symbol stays its number
        out, pl = [], places(secs)
        for (k,) in struct.iter_unpack('<I', s['raw']):
            y = syms.get(k)
            if y is None: out.append(f'#{k}'); continue
            nm = N(y['name']); out.append((m.get(nm, nm) if mapped else nm, y['cls'], secname(pl, y['sec']), y['value']))
        return tuple(out)
    def body(secs, syms, mapped):
        out = []
        for s in secs:
            if s['name'].startswith('.debug'): continue
            rel = []
            for off, si, ty in s['rel']:
                nm = N(syms[si]['name']) if si in syms else f'#{si}'
                rel.append((off, ty, m.get(nm, nm) if mapped else nm))
            raw = handlers(s, secs, syms, mapped) if s['name'] == '.sxdata' and s['size'] % 4 == 0 and not s['rel'] else s['raw']
            out.append((s['name'], s['ch'], s['size'], raw, tuple(rel)))
        return out
    bh, bn = body(hs, hy, True), body(ns, ny, False)
    if len(bh) != len(bn): bad.append(f'SECTIONS count {len(bh)} v {len(bn)}')
    for i, (x, y) in enumerate(zip(bh, bn)):
        if x[0] != y[0] or x[1] != y[1]: bad.append(f'SECTION {i} header {x[0]} {x[1]:#x} v {y[0]} {y[1]:#x}')
        if x[2] != y[2] or x[3] != y[3]: bad.append(f'SECTION {i} {x[0]} bytes differ ({x[2]} v {y[2]} bytes)')
        if x[4] != y[4]:
            d = [f'+{a[0]:x} {a[2][:60]} v {b[2][:60]}' for a, b in zip(x[4], y[4]) if a != b][:3]
            bad.append(f'SECTION {i} {x[0]} relocations differ ({len(x[4])} v {len(y[4])}): ' + '; '.join(d))
    for b in bad[:40]: print(b)
    print(f'OBJEQ_RENAME {"PASS" if not bad else "FAIL"} ({len(m)} map lines, {len(bh)} sections, {len(tn)} symbols)')
    return 0 if not bad else 1

if __name__ == '__main__':
    sys.exit(main(sys.argv[1], sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else None))
