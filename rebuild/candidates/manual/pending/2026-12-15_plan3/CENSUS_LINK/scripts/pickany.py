#!/usr/bin/env python3
"""pickany.py OBJDIR OUT.tsv : every external symbol that two or more census objects define in a pick-any COMDAT (selection other than 1),
grouped by its copies. A copy is (selection, size, raw bytes, relocation list with target names, anonymous-namespace hashes normalised): the
comdat_cmp.py comparison. Lists each symbol whose copies are not all identical, with every definer (address order), its copy class
(A, B, ... by first appearance in address order) and the copy an address-ordered link keeps (the first definer: VC7.1 keeps the first
pick-any COMDAT it reads). Also writes OUT.strong.tsv: symbols with a NODUPLICATES / plain-section definer and any other definer."""
import sys, os, re, struct, hashlib
AN = re.compile(r'\?A0x[0-9a-f]{8}'); N = lambda s: AN.sub('?A0x', s)
COMDAT = 0x1000
LOC = re.compile(r'^(\$L|\$SG|\$T)\d+$')
def read(path):
    d = open(path, 'rb').read()
    _, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0); strt = symp + nsym * 18
    def nm(o):
        r = d[o:o + 8]
        if r[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', r, 4)[0]; e = d.index(b'\0', strt + off); return d[strt + off:e].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    secs = [struct.unpack_from('<8sIIIIIIHHI', d, 20 + opt + k * 40) for k in range(nsec)]
    names = {}; sel = {}; defs = []; i = 0
    while i < nsym:
        o = symp + i * 18; n = nm(o); val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8); names[i] = n
        if cls == 3 and naux == 1 and val == 0 and sec > 0: sel.setdefault(sec, d[o + 18 + 14])
        if cls == 2 and sec > 0 and not n.startswith(('$', '.')): defs.append((n, sec, val))
        i += 1 + naux
    out = []
    for n, sec, val in defs:
        s = secs[sec - 1]; ch = s[9]; size, rptr, preloc, nrel = s[3], s[4], s[5], s[7]
        comdat = bool(ch & COMDAT); se = sel.get(sec, 0) if comdat else 0
        if comdat and se != 1:
            raw = d[rptr:rptr + size] if rptr else b''
            rel = []
            for j in range(nrel):
                va, si, ty = struct.unpack_from('<IIH', d, preloc + 10 * j); rel.append((va, ty, N(names.get(si, '?'))))
            h = hashlib.sha1(repr((se, size, raw, rel, val)).encode('latin1', 'replace')).hexdigest()[:12]
            rel2 = [(va, ty, LOC.sub(r'\1#', x)) for va, ty, x in rel]   # compiler-local $L / $SG numbers ignored
            h2 = hashlib.sha1(repr((se, size, raw, rel2, val)).encode('latin1', 'replace')).hexdigest()[:12]
            out.append((n, 'pickany', h + '/' + h2))
        else:
            out.append((n, 'strong' if not comdat else 'nodup', ''))
    return out
objdir, outp = sys.argv[1], sys.argv[2]
files = sorted(f for f in os.listdir(objdir) if f.endswith('.obj'))
by = {}
for k, f in enumerate(files):
    a = f[:-4]
    try: r = read(os.path.join(objdir, f))
    except Exception as x: print('unreadable', f, x, file=sys.stderr); continue
    for n, kind, h in r: by.setdefault(n, []).append((a, kind, h))
    if k % 5000 == 0: print('read', k, file=sys.stderr)
n_diff = 0; n_multi = 0
with open(outp, 'w') as f, open(outp.replace('.tsv', '.strong.tsv'), 'w') as g:
    f.write('symbol\tn_definers\tn_copies\tlocal_labels_only\tkept\tdefiners (address:copy, address order)\n')
    g.write('symbol\tn_definers\tstrong_or_nodup_definers\tall_definers (address:kind)\n')
    for n in sorted(by):
        L = by[n]
        if len(L) < 2: continue
        pk = [x for x in L if x[1] == 'pickany']; st = [x for x in L if x[1] != 'pickany']
        if st: g.write('%s\t%d\t%s\t%s\n' % (n, len(L), ' '.join(a for a, _, _ in st), ' '.join('%s:%s' % (a, k) for a, k, _ in L)))
        if len(pk) < 2: continue
        n_multi += 1
        cls = {}
        for a, _, h in pk: cls.setdefault(h.split('/')[0], chr(65 + len(cls)) if len(cls) < 26 else '#%d' % len(cls))
        if len(cls) == 1: continue
        n_diff += 1; lab = 'y' if len({h.split('/')[1] for _, _, h in pk}) == 1 else 'n'
        f.write('%s\t%d\t%d\t%s\t%s:%s\t%s\n' % (n, len(pk), len(cls), lab, pk[0][0], cls[pk[0][2].split('/')[0]], ' '.join('%s:%s' % (a, cls[h.split('/')[0]]) for a, _, h in pk)))
print('objects', len(files), 'symbols with 2+ pick-any definers', n_multi, 'of them with differing copies', n_diff, file=sys.stderr)
