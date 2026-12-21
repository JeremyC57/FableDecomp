#!/usr/bin/env python3
"""plan_batches.py TDIR OUTDIR [MAX=200] : GEN3 batch plan. Generatable = step 1 class i / GX, or T / Q with sub iii; a (family, body
hash, size) line in $STEMS with a generator stem; tracker status standin / split_unknown / agree_unverified; not owned (TDIR/OWNED_NOW.tsv);
not in $S/p7_inflight/GEN1.txt (EXCL_GEN1=1, the pilot's rows until it lands). Families (self spelling) are kept whole, packed largest
first into batches of at most MAX rows (a family over MAX is split by address). Writes OUTDIR/PLAN.tsv and OUTDIR/B<nn>.txt."""
import os, sys, csv, gzip, hashlib, json, collections
S = os.environ['S']; W = os.environ['W']; TD, OD = sys.argv[1], sys.argv[2]; MAX = int(sys.argv[3]) if len(sys.argv) > 3 else 200
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map'); os.environ.setdefault('REPO', W)
import match_bytes as mb
R = mb.Img(os.environ['FABLE_EXE'])
CAT = {}
for l in gzip.open(S + '/symmap_in/starts.tsv.gz', 'rt'):
    p = l.split('\t')
    if len(p) >= 3 and p[2] == 'function': CAT[p[0]] = int(p[1])
stems = {}
for l in open(os.environ['STEMS']).read().splitlines():
    if l.startswith('#') or l.startswith('family\t'): continue
    f = l.split('\t'); stems[(f[0], f[1], int(f[2]))] = (f[6], f[7])
NOSTEM = ('AGENT', 'HELD', 'NEEDS_STEM', 'NEEDS_RULING', '')
trk = json.load(open(S + '/census/out/trk/real.json'))
owned = {r['address'] for r in csv.DictReader(open(TD + '/OWNED_NOW.tsv'), delimiter='\t')} if os.path.exists(TD + '/OWNED_NOW.tsv') else set()
g1 = set(open(S + '/p7_inflight/GEN1.txt').read().split()) if os.environ.get('EXCL_GEN1') else set()
holdf = set(l.strip() for l in open(os.environ['HOLD_FAMILIES'])) - {''} if os.environ.get('HOLD_FAMILIES') else set()   # whole families held for a ruling
holdr = set()
lastonly = set(open(os.environ['LAST_ONLY']).read().split()) if os.environ.get('LAST_ONLY') else set()   # main: these go in the last batch
for f_ in os.environ.get('HOLD_ROWS', '').split():
    holdr |= {l.split('\t')[0] for l in open(f_).read().splitlines()[1:] if l.strip()}   # first column of a TSV with a header
fam = collections.defaultdict(list); why = collections.Counter(); out = []
for r in csv.DictReader(open(TD + '/CLASSES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
    a, c, sub = r['address'], r['class'], r['sub']
    gen = c in ('i', 'GX') or (c in ('T', 'Q') and sub == 'iii')
    st = (trk.get(a) or {}).get('status')
    n = CAT.get(a); bh = hashlib.sha1(mb.mask(R, int(a, 16), n)[0]).hexdigest()[:16] if n else None
    s = stems.get((r['self'], bh, n))
    if not gen: reason = 'class %s/%s' % (c, sub)
    elif st not in ('standin', 'split_unknown'): reason = 'status ' + str(st)   # GEN3: agree_unverified = unique spelling, no collision left (cosmetic, out of scope)
    elif not s: reason = 'no table line'
    elif s[0] in NOSTEM or s[0].startswith(('_', '(')): reason = 'no stem'
    elif r['self'] in holdf: reason = 'family held'
    elif a in holdr: reason = 'row held'
    elif a in lastonly and not os.environ.get('LAST'): reason = 'last batch only'
    elif a in owned: reason = 'owned'
    elif a in g1: reason = 'GEN1 inflight'
    else: reason = ''
    why[reason or 'OK'] += 1
    out.append((a, r['self'], c, sub, st, s[0] if s else '', reason))
    if not reason: fam[r['self']].append(a)
os.makedirs(OD, exist_ok=True)
batches = []
for f, al in sorted(fam.items(), key=lambda x: (-len(x[1]), x[0])):
    al = sorted(al)
    while al:
        chunk, al = al[:MAX], al[MAX:]
        for b in batches:
            if len(b) + len(chunk) <= MAX: b.extend(chunk); break
        else: batches.append(list(chunk))
bof = {a: i + 1 for i, b in enumerate(batches) for a in b}
with open(OD + '/PLAN.tsv', 'w') as o:
    o.write('address\tself\tclass\tsub\tstatus\tstem\texcluded\tbatch\n')
    for x in out: o.write('\t'.join(list(x) + ['B%02d' % bof[x[0]] if x[0] in bof else '-']) + '\n')
for i, b in enumerate(batches):
    open('%s/B%02d.txt' % (OD, i + 1), 'w').write('\n'.join(sorted(b)) + '\n')
print(dict(why)); print('batches', [len(b) for b in batches]); print('families', len(fam))
