#!/usr/bin/env python3
"""comdat_cmp.py <symbol> <a.obj> <b.obj> : object-level comparison of the COMDAT section that defines <symbol> in two COFF objects:
COMDAT selection, section size, raw section bytes, and the relocation list (offset, type, target symbol name). Prints one line per
field and a last line `IDENTICAL` or `DIFFERENT`; exit 0 only when identical (EXTRA_RULES 2026-11-24 condition 1: bytes, relocation
symbols and COMDAT selection, compared on the two objects, not by form).
(N1_TOOLS3) Options, for a HEAD copy compared with a kit's copy of the same function under the kit's respells (land_check step 5's
owner debt check): --sym-b=NAME  the symbol's name in b.obj (default <symbol>); --map=TSV  `old<TAB>new` lines (a header line `old new`
is skipped) applied to b's relocation target names; --norm-anon  the 8 hex digits of `?A0x` anonymous-namespace tokens are dropped from
relocation names on both sides. Without options the comparison and output are unchanged.
A `$L<number>` target in the function's own section (switch tables) is compared by its offset there, shown as `$L@+<offset>`: the compiler numbers
these labels per object, so the name says nothing (account B, 2026-12-22). A `$L` label in another section is still compared by name.
A static function (storage class 3) is found too when the object has no external of that name; static against external is DIFFERENT (line `linkage`,
printed only when a side is static). A symbol that an object does not define ends the run with a message and exit 2."""
import sys, struct, hashlib, re
def read(path, want):
    d = open(path, 'rb').read()
    _, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0)
    strt = symp + nsym * 18
    def nm(o):
        r = d[o:o + 8]
        if r[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', r, 4)[0]; e = d.index(b'\0', strt + off); return d[strt + off:e].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    secs = [struct.unpack_from('<8sIIIIIIHHI', d, 20 + opt + k * 40) for k in range(nsec)]
    syms = {}; sel = {}; lab = {}; i = 0; hit = None; stat = []
    while i < nsym:
        o = symp + i * 18; name = nm(o); val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
        syms[i] = name
        if re.fullmatch(r'\$L\d+', name) and sec > 0: lab[i] = (sec, val)
        if cls == 3 and naux and val == 0 and sec > 0 and name.startswith('.'):
            sel.setdefault(sec, struct.unpack_from('<B', d, o + 18 + 14)[0])
        if name == want and sec > 0 and cls == 2: hit = (sec, val)
        if name == want and sec > 0 and cls == 3 and typ == 0x20: stat.append((sec, val))
        i += 1 + naux
    if hit is None and len(stat) != 1: print(f'{want}: {len(stat) if stat else "no"} definition{"s" if stat else ""} in {path}\nDIFFERENT'); sys.exit(2)
    sec, val = hit or stat[0]; s = secs[sec - 1]; size, ptr, rel, nrel = s[3], s[4], s[5], s[7]
    raw = d[ptr:ptr + size]
    rels = [struct.unpack_from('<IIH', d, rel + 10 * k) for k in range(nrel)]
    rels = [(va, ty, f'$L@+{lab[si][1]:x}' if si in lab and lab[si][0] == sec else syms.get(si, '?')) for va, si, ty in rels]
    return dict(linkage='external' if hit else 'static', selection=sel.get(sec), size=size, value=val, bytes=hashlib.sha1(raw).hexdigest(), relocs=rels)
opt = {o.split('=', 1)[0]: (o.split('=', 1)[1] if '=' in o else True) for o in sys.argv[1:] if o.startswith('--')}
sym, a, b = [o for o in sys.argv[1:] if not o.startswith('--')][:3]; x, y = read(a, sym), read(b, opt.get('--sym-b', sym)); same = True
if opt.get('--map'):
    m = dict(l.split('\t')[:2] for l in open(opt['--map']).read().splitlines() if l.count('\t') >= 1 and l.split('\t')[0] != 'old')
    y['relocs'] = [(va, ty, m.get(n, n)) for va, ty, n in y['relocs']]
if opt.get('--norm-anon'):
    for z in (x, y): z['relocs'] = [(va, ty, re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', n)) for va, ty, n in z['relocs']]
for k in (('linkage',) if 'static' in (x['linkage'], y['linkage']) else ()) + ('selection', 'size', 'value', 'bytes'):
    ok = x[k] == y[k]; same &= ok; print(f'{k}\t{x[k]}\t{y[k]}\t{"same" if ok else "DIFF"}')
ok = x['relocs'] == y['relocs']; same &= ok
print(f'relocs\t{len(x["relocs"])}\t{len(y["relocs"])}\t{"same" if ok else "DIFF"}')
for r in x['relocs']: print(f'  reloc\t+{r[0]:x}\ttype {r[1]}\t{r[2]}')
print('IDENTICAL' if same else 'DIFFERENT'); sys.exit(0 if same else 1)
