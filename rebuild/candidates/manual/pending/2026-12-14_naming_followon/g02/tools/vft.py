# vft.py <obj>... : ??_7CSoundEvent@@6B@ as each object emits it, slot by slot, against the retail table at 0x012B3674
# (libpk has no RTTI, so coordinator/vtgate2.py cannot find the table). A slot symbol's address = last self_symbols line, else reloc_bindings.
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pe
R = os.environ['FABLE_ROOT']
retail = struct.unpack('<12I', pe.rd(0x12b3674, 48))
selfs = {}
for l in open(R + '/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2 and q[1]: selfs[q[1]] = int(q[0], 16)   # last line wins per symbol too
last = {}
for l in open(R + '/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2: last[q[0]] = q[1]
selfs = {s: int(a, 16) for a, s in last.items() if s}
binds = {}
for l in open(R + '/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q = l.split('\t'); binds.setdefault(q[0], set()).add(int(q[1], 16))
bad = 0
for o in sys.argv[1:]:
    d = open(o, 'rb').read(); nsec, = struct.unpack_from('<H', d, 2); symoff, nsym = struct.unpack_from('<II', d, 8)
    strtab = symoff + 18 * nsym
    def name(i):
        raw = d[symoff + 18 * i: symoff + 18 * i + 8]
        if raw[:4] == b'\0\0\0\0':
            off, = struct.unpack_from('<I', raw, 4); e = d.index(b'\0', strtab + off); return d[strtab + off:e].decode()
        return raw.rstrip(b'\0').decode()
    i = 0; vsec = None
    while i < nsym:
        val, sec, typ, scl, naux = struct.unpack_from('<IhHBB', d, symoff + 18 * i + 8)
        if name(i) == '??_7CSoundEvent@@6B@': vsec = sec; voff = val
        i += 1 + naux
    if vsec is None: print(os.path.basename(o), 'no ??_7CSoundEvent@@6B@'); continue
    so = 20 + 40 * (vsec - 1); size, ptr, relptr, _, nrel = struct.unpack_from('<IIIIH', d, so + 16)
    rel = {}
    for k in range(nrel):
        va, si, ty = struct.unpack_from('<IIH', d, relptr + 10 * k); rel[va - voff] = name(si)
    print(os.path.basename(o), 'slots', len(rel))
    for s in range(12):
        sym = rel.get(4 * s); a = selfs.get(sym); src = 'self'
        if a is None and sym in binds and len(binds[sym]) == 1: a = next(iter(binds[sym])); src = 'binding'
        ok = a == retail[s]; bad += not ok
        print('  slot %2d retail %08x %s %-8s %s' % (s, retail[s], 'OK ' if ok else 'BAD', src if a is not None else 'none', sym))
print('vftable 0x012B3674: BAD', bad); sys.exit(1 if bad else 0)
