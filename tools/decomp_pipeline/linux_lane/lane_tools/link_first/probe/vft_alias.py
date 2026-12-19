#!/usr/bin/env python3
"""vft_alias.py <objdir> <unresolved.tsv> <rows.tsv> <out_alias.rsp> <out.tsv>: resolve unresolved symbols referenced from
row-emitted primary vftables (??_7<Name>@@6B@) through the retail vftable of <Name> (RTTI type descriptor .?AV/.?AU<Name>@@ ->
complete object locator with offset 0 -> the vftable whose [-1] is that locator): slot k of the object's vftable relocates against
symbol s; retail slot k holds address t; if t is a landed row, alias s -> that row's self symbol ($SELF: addr<TAB>symbol).
Only symbols whose every vftable use gives the same t."""
import sys, os, struct, re, collections
objd, unp, rowsp, outp, outt = sys.argv[1:6]
exe = open(os.environ['FABLE_EXE'], 'rb').read()
pe = struct.unpack_from('<I', exe, 0x3c)[0]; nsec = struct.unpack_from('<H', exe, pe + 6)[0]; opt = struct.unpack_from('<H', exe, pe + 20)[0]
IB = 0x400000; secs = []
for i in range(nsec):
    nm, vs, va, rs, rp = struct.unpack_from('<8sIIII', exe, pe + 24 + opt + 40 * i); secs.append((va + IB, vs, rp, rs))
def rd(v):
    for va, vs, rp, rs in secs:
        if va <= v < va + rs - 3: return struct.unpack_from('<I', exe, rp + v - va)[0]
def va_of(o):
    for va, vs, rp, rs in secs:
        if rp <= o < rp + rs: return va + o - rp
td = {}
for m in re.finditer(rb'\.\?A[VU]([^\x00]{1,800}?)@@\x00', exe):
    v = va_of(m.start())
    if v: td.setdefault(m.group(1).decode('latin1'), v - 8)
tdset = set(td.values()); colset = {}
for va, vs, rp, rs in secs:
    blob = exe[rp:rp + rs]
    for i in range(0, len(blob) - 16, 4):
        sig, off, cd, ptd = struct.unpack_from('<IIII', blob, i)
        if sig == 0 and off == 0 and ptd in tdset: colset[va + i] = ptd
vft = collections.defaultdict(list)
for va, vs, rp, rs in secs:
    blob = exe[rp:rp + rs]
    for i in range(0, len(blob) - 4, 4):
        v = struct.unpack_from('<I', blob, i)[0]
        if v in colset: vft[colset[v]].append(va + i + 4)
name2vft = {n: vft[t][0] for n, t in td.items() if len(vft.get(t, [])) == 1}
print(f'retail: {len(td)} type descriptors, {len(colset)} offset-0 locators, {len(name2vft)} classes with one primary vftable', file=sys.stderr)
unres = {}
for l in open(unp).read().splitlines()[1:]:
    q = l.split('\t'); unres[q[1]] = q[0]
selfsym = dict(l.split('\t')[:2] for l in open(os.environ['SELF']).read().splitlines() if '\t' in l)
rows = set(l.split('\t')[0] for l in open(rowsp).read().splitlines()[1:])
pairs = collections.defaultdict(set); stats = collections.Counter()
for fn in sorted(os.listdir(objd)):
    if not fn.endswith('.obj'): continue
    b = open(os.path.join(objd, fn), 'rb').read()
    if b.find(b'??_7') < 0: continue
    _, ns, _, symp, nsym, op, _ = struct.unpack_from('<HHIIIHH', b, 0)
    strt = symp + 18 * nsym
    def sname(raw):
        if raw[:4] == b'\0\0\0\0':
            o = struct.unpack_from('<I', raw, 4)[0]; e = b.index(b'\0', strt + o); return b[strt + o:e].decode('latin1')
        return raw.rstrip(b'\0').decode('latin1')
    syms = {}; vsyms = []; i = 0
    while i < nsym:
        raw = b[symp + 18 * i: symp + 18 * i + 8]; val, sec, typ, scl, naux = struct.unpack_from('<IhHBB', b, symp + 18 * i + 8)
        n = sname(raw); syms[i] = n
        m = re.match(r'^\?\?_7(.+)@@6B@$', n)
        if m and sec > 0: vsyms.append((m.group(1), sec, val))
        i += 1 + naux
    for cname, sec, base in vsyms:
        v = name2vft.get(cname)
        if v is None: stats['obj_vftable_class_not_in_retail_rtti'] += 1; continue
        stats['obj_vftables_mapped'] += 1
        nm, vs, va, sz, praw, prel, pln, nrel, nln, ch = struct.unpack_from('<8sIIIIIIHHI', b, 20 + op + 40 * (sec - 1))
        for r in range(nrel):
            ra, si, rt = struct.unpack_from('<IIH', b, prel + 10 * r)
            if ra < base: continue
            s = syms.get(si, '')
            if s not in unres: continue
            t = rd(v + 4 * ((ra - base) // 4))
            if t is not None: pairs[s].add('%08x' % t)
al = []; tsv = []
for s, ts in sorted(pairs.items()):
    if len(ts) != 1: stats['ambiguous_symbol'] += 1; tsv.append(('ambiguous', s, ','.join(sorted(ts)), '')); continue
    t = next(iter(ts))
    if t not in rows: stats['target_not_a_row'] += 1; tsv.append(('target_not_a_row', s, t, '')); continue
    to = selfsym.get(t)
    if not to or to == s: stats['no_self'] += 1; tsv.append(('no_self', s, t, to or '')); continue
    stats['alias'] += 1; al.append((s, to)); tsv.append(('alias', s, t, to))
open(outp, 'w').write(''.join(f'/ALTERNATENAME:{s}={to}\n' for s, to in al))
with open(outt, 'w') as f:
    f.write('result\tsymbol\tretail_target\tto\n'); f.writelines('\t'.join(x) + '\n' for x in tsv)
for k, v in sorted(stats.items()): print(k, v)
print('aliased symbols by class:', collections.Counter(unres[s] for s, _ in al).most_common())
