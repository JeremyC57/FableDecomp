"""gdel_rtti.py EXE: landed ??_G / ??_E rows whose class differs from the class of every RTTI vftable that points at them (origin: 0x00834CD0)."""
import re, struct, sys, collections, array
d = open(sys.argv[1], 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, pe + 6)[0]; so = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]; B = 0x400000
secs = [(d[so+40*i:so+40*i+8].rstrip(b'\0').decode(),) + struct.unpack_from('<IIII', d, so + 40*i + 8) for i in range(n)]
def off(va):
    r = va - B
    for _, vs, rv, rs, po in secs:
        if rv <= r < rv + min(vs, rs): return po + r - rv
def dw(va): o = off(va); return struct.unpack_from('<I', d, o)[0] if o is not None and o + 4 <= len(d) else None
def cls(col):
    if off(col) is None or dw(col) != 0: return None
    td = dw(col + 12); o = off(td) if td else None
    if o is None or d[o+8:o+11] not in (b'.?A',): return None
    return d[o+8:d.index(b'\0', o+8)].decode('latin1')[4:]
text = next(s for s in secs if s[0] == '.text'); lo, hi = B + text[2], B + text[2] + text[1]; isf = lambda v: v is not None and lo <= v < hi
rows = {}
for l in open('rebuild/oracles/self_symbols.tsv', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if q[1].startswith(('??_G', '??_E')): rows[int(q[0], 16)] = q[1]
hold = collections.defaultdict(set); nt = 0
for nm, vs, rv, rs, po in secs:
    if nm not in ('.rdata', '.data'): continue
    m = min(vs, rs) // 4; a = array.array('I'); a.frombytes(d[po:po + m*4]); i = 0
    while i < m - 1:
        c = cls(a[i]) if a[i] >= B and isf(a[i+1]) else None
        if not c: i += 1; continue
        j = i + 1; nt += 1
        while j < m and isf(a[j]) and not (j > i + 1 and a[j-1] and cls(a[j-1])):
            if a[j] in rows: hold[a[j]].add((c, B + rv + 4*(i+1), j - i - 1))
            j += 1
        i = j
print('RTTI tables', nt, 'landed ??_G/_E', len(rows), 'held by an RTTI table', len(hold)); bad = []
for a, h in sorted(hold.items()):
    s = rows[a]; me = re.match(r'\?\?_[GE](.*?@@)[A-Z]', s); me = me.group(1) if me else s
    N = lambda x: re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', x)
    if N(me) not in {N(c) for c, _, _ in h}: bad.append((a, s, h))
print('class not among its tables', len(bad))
for a, s, h in bad: print('%08x\t%s\t%s' % (a, s, ' '.join('%s@%08x[%d]' % (c, t, k) for c, t, k in sorted(h, key=lambda x: x[1])[:4]) + (' +%d' % (len(h) - 4) if len(h) > 4 else '')))
