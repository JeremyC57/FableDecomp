#!/usr/bin/env python3
"""causes.py TREE OBJDIR PICKANY_DIFF_annot.tsv OUT.tsv : for every symbol whose address-ordered link keeps a copy other than the home's
(home_kept n), compare the kept copy with the home's copy and name the cause, in this order:
  flags        the two rows' catalog CompilerFlags differ in an optimisation / frame switch (/O1 /Os /Ot /Ox /Oy- /Ob* /Og ...): size mode or
               frame mode, the same source compiled another way
  outofline    the kept copy calls a function the home's copy does not call, and its section is larger or equal: an inline body the
               caller's TU sees only as a declaration (the S2_SELFIX StatGetTypeName class)
  inlined      the home's copy calls a function the kept copy does not: the caller's TU inlines a body the home calls
  standin      both copies call something the other does not, and a kept-side callee is a stand-in (naming_status STANDIN, `_Retail`,
               `_Stub`, an address suffix): the caller's model spells or stubs another callee
  outofline /  (both call something the other does not, no stand-in) the kept copy is smaller / larger than the home's: it calls out of
  inlined      line what the home inlines (or the reverse); the size decides
  names        both call something the other does not, same size: two spellings of the same callees
  codegen      same relocation names, different bytes: same calls, different code (model layout, inline depth, registers)
One line per symbol, and a summary per cause on stderr."""
import sys, os, re, struct, collections
T, OD, src, outp = sys.argv[1:5]
sys.path.insert(0, T + '/tools/decomp_pipeline'); sys.dont_write_bytecode = True
import naming_status as NS
STAND = re.compile(r'_Retail|_Stub|_[0-9a-f]{8}@|[0-9a-f]{8}@@|Stand|_Native|Local|Model|_Thunk|Helper', re.I)
AN = re.compile(r'\?A0x[0-9a-f]{8}'); LOC = re.compile(r'^(\$L|\$SG|\$T)\d+$')
OPT = re.compile(r'^/(O[12sxtdgiby]-?|Ob\d|Oy-?|G[sy]-?|Gr|Gz|Gd)$')
ps = open(T + '/rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", b))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
def flags(a):
    kv = ent.get(a, {}); fl = kv.get('CompilerFlags', '').split()
    try: s = open(T + '/rebuild/src/compiled/' + kv.get('Source', '-'), encoding='utf-8', errors='replace').read(3000)
    except OSError: s = ''
    m = re.search(r'^// Flags:\s*(.*)$', s, re.M)
    return frozenset(f for f in fl if OPT.match(f)), (m.group(1).strip() if m else '')
cache = {}
def sect(a, sym):
    if (a, sym) in cache: return cache[(a, sym)]
    d = open(os.path.join(OD, a + '.obj'), 'rb').read()
    _, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0); strt = symp + nsym * 18
    def nm(o):
        r = d[o:o + 8]
        if r[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', r, 4)[0]; e = d.index(b'\0', strt + off); return d[strt + off:e].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    names = {}; home = None; i = 0
    while i < nsym:
        o = symp + i * 18; n = nm(o); val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8); names[i] = n
        if n == sym and sec > 0 and cls == 2: home = sec
        i += 1 + naux
    s = struct.unpack_from('<8sIIIIIIHHI', d, 20 + opt + (home - 1) * 40)
    size, rptr, preloc, nrel = s[3], s[4], s[5], s[7]
    rel = []
    for j in range(nrel):
        va, si, ty = struct.unpack_from('<IIH', d, preloc + 10 * j); x = AN.sub('?A0x', names.get(si, '?')); rel.append(LOC.sub(r'\1#', x))
    r = (size, d[rptr:rptr + size] if rptr else b'', rel); cache[(a, sym)] = r; return r
L = open(src).read().splitlines(); h = L[0].split('\t'); ix = {k: i for i, k in enumerate(h)}
cnt = collections.Counter(); ex = collections.defaultdict(list)
with open(outp, 'w') as f:
    f.write('symbol\tcause\thome\tkept\thome_size\tkept_size\tdetail\n')
    for l in L[1:]:
        q = l.split('\t')
        if q[ix['home_kept']] != 'n': continue
        sym = q[0]; defs = dict(x.split(':') for x in q[ix['definers (address:copy, address order)']].split())
        hc = q[ix['home_copy']]; home = next(a for a in q[ix['home']].split() if defs.get(a) == hc); kept = q[ix['kept']].split(':')[0]
        hs, hb, hr = sect(home, sym); ks, kb, kr = sect(kept, sym)
        fh, fk = flags(home), flags(kept)
        hset, kset = collections.Counter(hr), collections.Counter(kr)
        extra_k = sorted((kset - hset).keys()); extra_h = sorted((hset - kset).keys())
        if fh[0] != fk[0]:
            cause = 'flags'; det = 'home %s / kept %s' % (' '.join(sorted(fh[0])) or 'default', ' '.join(sorted(fk[0])) or 'default')
        elif extra_k and not extra_h:
            cause = 'outofline'; det = 'kept calls ' + ' '.join(x[:80] for x in extra_k[:3])
        elif extra_h and not extra_k:
            cause = 'inlined'; det = 'home calls ' + ' '.join(x[:80] for x in extra_h[:3])
        elif extra_k or extra_h:
            sk = [x for x in extra_k if NS.STANDIN.search(x) or STAND.search(x)]
            cause = 'standin' if sk else ('outofline' if ks < hs else 'inlined' if ks > hs else 'names'); det = 'kept %s | home %s' % (' '.join(x[:70] for x in extra_k[:2]), ' '.join(x[:70] for x in extra_h[:2]))
        else:
            cause = 'codegen'; det = 'same %d relocation names' % len(hr)
        cnt[cause] += 1; ex[cause].append(sym)
        f.write('\t'.join([sym, cause, home, kept, str(hs), str(ks), det]) + '\n')
for k, v in cnt.most_common(): print(k, v, ex[k][0][:100], file=sys.stderr)
