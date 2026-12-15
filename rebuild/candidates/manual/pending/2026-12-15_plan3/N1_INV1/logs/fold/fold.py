#!/usr/bin/env python3
"""fold.py TRIAGE.tsv OBJDIR : for identical two-home symbols, show (1) the COMDAT selection of each home's census object section,
(2) whether the retail bytes at each home address are equal over the object length (relocation fields masked), (3) the count of
retail E8/E9 rel32 references and dir32 pointers to each address. Distinct addresses each referenced = not folded."""
import sys, struct, re, collections
sys.path.insert(0, '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/adv'); import rdis
T, OD = sys.argv[1:3]; want = sys.argv[3:] if len(sys.argv) > 3 else None
def obj(path, sym):
    d = open(path, 'rb').read(); _, nsec, _, symp, nsym, op, _ = struct.unpack_from('<HHIIIHH', d, 0); strt = symp + nsym * 18
    def nm(o):
        r = d[o:o + 8]
        if r[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', r, 4)[0]; e = d.index(b'\0', strt + off); return d[strt + off:e].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    sc = [struct.unpack_from('<8sIIIIIIHHI', d, 20 + op + k * 40) for k in range(nsec)]; sel = {}; i = 0; tgt = None
    while i < nsym:
        o = symp + i * 18; n = nm(o); val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
        if cls == 3 and naux and val == 0 and n.startswith('.text'):
            sel[sec] = d[o + 18 + 14]
        if n == sym and cls == 2 and sec > 0: tgt = (sec, val)
        i += 1 + naux
    if not tgt: return None
    s = sc[tgt[0] - 1]; size, praw, preloc, nrel = s[3], s[4], s[5], s[7]
    rel = [struct.unpack_from('<IIH', d, preloc + 10 * j)[0] - tgt[1] for j in range(nrel)]
    return sel.get(tgt[0]), size - tgt[1], rel, s[9]
text = [s for s in rdis.secs if s[0] == 0x401000][0]
a0, vs, ro, rs = text; tb = rdis.d[ro:ro + rs]
def refs(addr):
    n = 0; p32 = struct.pack('<I', addr)
    for m in re.finditer(re.escape(p32), tb): n += 1  # dir32 pointer anywhere in .text
    c = 0
    for i in range(len(tb) - 5):
        pass
    return n
# rel32 index built once
import array
rel = collections.Counter()
for i in range(len(tb) - 5):
    op = tb[i]
    if op == 0xE8 or op == 0xE9:
        v = struct.unpack_from('<i', tb, i + 1)[0]; rel[(a0 + i + 5 + v) & 0xffffffff] += 1
dr = collections.Counter()
for sec in rdis.secs:
    va, vsz, rof, rsz = sec; b = rdis.d[rof:rof + rsz]
    for j in (range(0, len(b) - 3) if va == 0x401000 else range(0, len(b) - 3, 4)):
        dr[struct.unpack_from('<I', b, j)[0]] += 1
for l in open(T).read().splitlines()[1:]:
    q = l.split('\t'); sym = q[0]
    if 'agree' not in q[2] and not want: continue
    if want and sym not in want: continue
    homes = [x.split(':')[0] for x in q[5].split()]
    info = []
    for h in homes:
        o = obj('%s/%s.obj' % (OD, h), sym) if __import__('os').path.exists('%s/%s.obj' % (OD, h)) else None
        info.append((h, o))
    ln = max((o[1] for h, o in info if o), default=0)
    masks = set()
    for h, o in info:
        if o:
            for r in o[2]: masks.update(range(r, r + 4))
    bs = []
    for h, o in info:
        b = bytearray(rdis.rd(int(h, 16), ln))
        for m in masks:
            if m < len(b): b[m] = 0
        bs.append(bytes(b))
    eq = len(set(bs)) == 1
    out = [sym, 'len=%d' % ln, 'retail_eq=%s' % eq]
    for h, o in info:
        a = int(h, 16); out.append('%s[sel=%s rel32=%d dir32=%d]' % (h, o[0] if o else '-', rel[a], dr[a]))
    print('\t'.join(out))
