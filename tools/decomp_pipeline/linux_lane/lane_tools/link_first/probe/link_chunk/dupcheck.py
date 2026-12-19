#!/usr/bin/env python3
"""dupcheck.py: re-check the strong duplicates (D1 / D2 / D3, and the W3 copies) on the head objects in $LC/obj, and compare every
copy with the home definition: function bytes with relocation fields masked, plus the relocation target names in order
(anonymous-namespace hashes and per-TU $S/$E names blanked). Writes $LC/DUPCHECK.tsv (one line per item x copy) and prints counts.
Owner's split for D2 / D3: (i) copy row of the same class as the symbol or the home row; (ii) other class, copy IDENTICAL to the
home; (iii) other class, copy differs."""
import os, sys, struct, csv, re, collections, glob
csv.field_size_limit(10 ** 9)
LC = os.environ['LC']; OBJ = LC + '/obj'
_cache = {}
def load(o):
    if o in _cache: return _cache[o]
    p = '%s/%s.obj' % (OBJ, o)
    if not os.path.exists(p): _cache[o] = None; return None
    b = open(p, 'rb').read()
    mach, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', b, 0)
    secs = []
    for i in range(nsec):
        nm, vs, va, sz, praw, prel, pln, nrel, nln, ch = struct.unpack_from('<8sIIIIIIHHI', b, 20 + opt + 40 * i)
        secs.append(dict(name=nm.rstrip(b'\0').decode('latin1'), size=sz, ch=ch, raw=praw, prel=prel, nrel=nrel, sel=0))
    strt = symp + 18 * nsym
    def sname(raw):
        if raw[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', raw, 4)[0]; e = b.index(b'\0', strt + off); return b[strt + off:e].decode('latin1')
        return raw.rstrip(b'\0').decode('latin1')
    syms = {}; byname = {}; i = 0; persec = collections.defaultdict(list)
    while i < nsym:
        raw = b[symp + 18 * i: symp + 18 * i + 8]
        val, sec, typ, scl, naux = struct.unpack_from('<IhHBB', b, symp + 18 * i + 8)
        name = sname(raw)
        if scl == 3 and naux == 1 and val == 0 and sec > 0 and name == secs[sec - 1]['name']:
            sel = struct.unpack_from('<IHHIHB', b, symp + 18 * (i + 1))[5]; secs[sec - 1]['sel'] = sel
        syms[i] = (name, val, sec, scl)
        if sec > 0 and scl in (2, 3) and name != secs[sec - 1]['name'] and not name.startswith('$'):
            persec[sec].append(val)
            if scl == 2: byname[name] = (val, sec)
        i += 1 + naux
    _cache[o] = dict(b=b, secs=secs, syms=syms, byname=byname, persec=persec); return _cache[o]
NORM = re.compile(r'\?A0x[0-9a-f]{8}|_\$[SE]\d+|\$S\d+')
def body(o, sym):
    """(strength, bytes with reloc fields zeroed, [reloc target names]) of sym's definition in object o, or None"""
    x = load(o)
    if not x or sym not in x['byname']: return None
    val, sec = x['byname'][sym]; s = x['secs'][sec - 1]
    comdat = bool(s['ch'] & 0x1000); strong = (not comdat) or s['sel'] == 1
    ends = sorted(v for v in x['persec'][sec] if v > val); end = ends[0] if ends and not comdat else s['size']
    if comdat and s['sel'] != 1: end = s['size']
    bb = bytearray(x['b'][s['raw'] + val: s['raw'] + end]); rel = []
    for r in range(s['nrel']):
        ra, sidx, rt = struct.unpack_from('<IIH', x['b'], s['prel'] + 10 * r)
        if val <= ra < end:
            bb[ra - val: ra - val + 4] = b'\0\0\0\0'; n = x['syms'].get(sidx, ('?',))[0]
            rel.append((ra - val, rt, NORM.sub('#', n)))
    return strong, bytes(bb), rel
def rd(pat):
    for f in sorted(glob.glob(pat)):
        yield from csv.DictReader(open(f, errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE)
# rows.tsv of the head build: thin rows map to their parent object
parent = {}
for r in csv.DictReader(open(LC + '/rows.tsv'), delimiter='\t'):
    if r['kind'] == 'thin' and r['includes']: parent[r['addr']] = r['includes'].split(',')[0]
def objof(a): return parent.get(a, a)
cl = {r['item']: r for r in csv.DictReader(open(LC + '/CLASSIFY.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)}
out = []; cnt = collections.Counter(); ex = collections.defaultdict(list)
for it, r in cl.items():
    c = r['class']
    if c not in ('D1', 'D2', 'D3', 'W3'): continue
    s = r['symbol']; objs = r['rows'].split(',')
    if c == 'W3':
        objs = [r['sub'].split(':', 1)[1]]
    defs = {o: body(objof(o), s) for o in objs}; defs = {o: q for o, q in defs.items() if q}
    strong_now = list(defs)          # every definer counts once any of them is strong (a non-COMDAT or NODUPLICATES copy beside a pick-any one is LNK2005 too)
    if c in ('D1', 'D3', 'D2') and (len(defs) < 2 or not any(q[0] for q in defs.values())):
        cnt[(c, 'fixed_at_head')] += 1; out.append((it, c, s, '', '', 'fixed_at_head', 'strong definers now %d of %d' % (len(strong_now), len(objs)))); continue
    if c == 'D1': cnt[(c, 'open')] += 1; out.append((it, c, s, '', '', 'open', ' '.join(strong_now))); continue
    home = ''
    if c == 'D2':
        m = re.search(r'home=([0-9a-f]{8})', r['proposed_names']); home = m.group(1) if m else ''
    if c == 'W3':
        home = r['rows'].split(',')[0]       # the retail target row
    subs = dict(x.split(':') for x in r['sub'].split() if ':' in x and c == 'D2')
    hb = body(objof(home), s) if home else None
    if c == 'D3':        # no home: the first strong definer (else the first) stands in as the reference copy
        home = ([o for o in strong_now if defs[o][0]] or strong_now)[0]; hb = defs[home]
    for o in strong_now:
        if o == home: continue
        ob = body(objof(o), s)
        same = 'nohome' if not hb else ('IDENTICAL' if hb[1] == ob[1] and hb[2] == ob[2] else 'BYTES_EQ_RELOC_DIFF' if hb[1] == ob[1] else 'DIFFER')
        if c == 'D2': sc = 'i' if subs.get(o) == 'i' else ('ii' if same == 'IDENTICAL' else 'iii')
        elif c == 'D3':
            sc = 'ii' if same == 'IDENTICAL' else 'iii'
        else: sc = 'w3_' + ('identical' if same == 'IDENTICAL' else 'differs')
        stg = ('S' if ob[0] else 'w') + ('S' if hb and hb[0] else 'w')     # copy / home strength
        cnt[(c, sc)] += 1; cnt[(c, sc, same)] += 1; cnt[(c, sc, 'copy/home', stg)] += 1; out.append((it, c, s, home, o, sc, same + ' ' + stg))
        if len(ex[(c, sc)]) < 6: ex[(c, sc)].append((it, s, home, o, same, len(ob[1])))
with open(LC + '/DUPCHECK.tsv', 'w') as f:
    f.write('item\tclass\tsymbol\thome\tcopy\tsub\tcompare\n')
    for o in out: f.write('\t'.join(str(x) for x in o) + '\n')
for k, v in sorted(cnt.items()): print(v, k)
print('items with any open copy:', collections.Counter((o[1]) for o in out if o[5] != 'fixed_at_head' and o[1] in ('D2', 'D3', 'W3') and True))
for k, v in sorted(ex.items()):
    for e in v: print('EX', k, e)
