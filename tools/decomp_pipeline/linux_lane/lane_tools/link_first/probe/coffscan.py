#!/usr/bin/env python3
"""coffscan.py <objdir> <out.tsv>: one line per external symbol of every COFF object:
obj  D|U|C|W  symbol  section_name  comdat_sel  size  checksum  isfunc   (D defined, U undefined, C common, W weak external)
plus A lines for .drectve /alternatename:from=to and S lines for static (internal-linkage) function definitions."""
import sys, os, struct, re
d, outp = sys.argv[1], sys.argv[2]
out = open(outp, 'w')
for fn in sorted(os.listdir(d)):
    if not fn.endswith('.obj'): continue
    o = fn[:-4]; b = open(os.path.join(d, fn), 'rb').read()
    mach, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', b, 0)
    secs = []
    for i in range(nsec):
        nm, vs, va, sz, praw, prel, pln, nrel, nln, ch = struct.unpack_from('<8sIIIIIIHHI', b, 20 + opt + 40 * i)
        secs.append([nm.rstrip(b'\0').decode('latin1'), sz, ch, praw, 0, 0])   # name, size, chars, raw, sel, checksum
    strt = symp + 18 * nsym
    def sname(raw):
        if raw[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', raw, 4)[0]; e = b.index(b'\0', strt + off); return b[strt + off:e].decode('latin1')
        return raw.rstrip(b'\0').decode('latin1')
    i = 0; syms = []
    while i < nsym:
        raw = b[symp + 18 * i: symp + 18 * i + 8]
        val, sec, typ, scl, naux = struct.unpack_from('<IhHBB', b, symp + 18 * i + 8)
        name = sname(raw)
        if scl == 3 and naux == 1 and val == 0 and sec > 0 and name == secs[sec - 1][0]:
            ln, nr, nl, ck, num, sel = struct.unpack_from('<IHHIHB', b, symp + 18 * (i + 1))
            secs[sec - 1][4] = sel; secs[sec - 1][5] = ck
        syms.append((name, val, sec, typ, scl, naux, i))
        i += 1 + naux
    for name, val, sec, typ, scl, naux, idx in syms:
        isf = 1 if (typ >> 4) == 2 else 0
        if scl == 2:
            if sec > 0:
                s = secs[sec - 1]; sel = s[4] if (s[2] & 0x1000) else 0
                out.write(f'{o}\tD\t{name}\t{s[0]}\t{sel}\t{s[1]}\t{s[5]:08x}\t{isf}\n')
            elif sec == 0 and val == 0: out.write(f'{o}\tU\t{name}\t\t\t\t\t{isf}\n')
            elif sec == 0: out.write(f'{o}\tC\t{name}\t\t\t{val}\t\t{isf}\n')
        elif scl == 105: out.write(f'{o}\tW\t{name}\t\t\t\t\t{isf}\n')
        elif scl == 3 and sec > 0 and isf: out.write(f'{o}\tS\t{name}\t{secs[sec-1][0]}\t\t\t\t1\n')
    # R lines: undefined external -> owner symbol of each section that relocates against it (the COMDAT's symbol, else the
    # first named symbol in that section)
    owner = {}; byidx = {}
    for name, val, sec, typ, scl, naux, idx in syms:
        byidx[idx] = (name, sec, scl, val)
        if sec > 0 and name != secs[sec - 1][0] and not name.startswith('$') and sec not in owner and scl in (2, 3): owner[sec] = name
    seen = set()
    for si in range(nsec):
        nm, vs, va, sz, praw, prel, pln, nrel, nln, ch = struct.unpack_from('<8sIIIIIIHHI', b, 20 + opt + 40 * si)
        for r in range(nrel):
            ra, sidx, rt = struct.unpack_from('<IIH', b, prel + 10 * r)
            x = byidx.get(sidx)
            if x and x[1] == 0 and x[2] == 2 and x[3] == 0:
                k = (x[0], si)
                if k in seen: continue
                seen.add(k); out.write(f'{o}\tR\t{x[0]}\t{secs[si][0]}\t{owner.get(si + 1, "")}\t\t\t\n')
    for s in secs:
        if s[0] == '.drectve':
            t = b[s[3]:s[3] + s[1]].decode('latin1')
            for m in re.finditer(r'/alternatename:(\S+?)=(\S+)', t, re.I): out.write(f'{o}\tA\t{m.group(1)}\t{m.group(2)}\t\t\t\t\n')
out.close()
