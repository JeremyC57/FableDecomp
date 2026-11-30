#!/usr/bin/env python3
"""pilotpick489.py <rank rows.tsv> <out.tsv>: pilot candidates for the self-retype route (NF489, no compiles). Keeps TYPES_ONLY rows
with one differing position and reports, per row: family, the table lines binding the OLD self spelling (reloc_bindings.tsv symbol =
landed_self: the known callers), landed sources naming the member identifier (census size), and stay-off flags (thin / Option S row,
T3_PORT_QUEUE mention, pending RESERVED.tsv, a lock held by another owner, an NF488 batch row, a by-value PDB type)."""
import sys, os, re, csv, glob, collections
R = '/home/user/FableDecomp'; S = os.environ['S']
rk, out = sys.argv[1:3]
rows = [r for r in csv.DictReader(open(rk), delimiter='\t') if r['class'] == 'TYPES_ONLY' and r['n_diff'] == '1']
cat = {}
t = open(R + '/rebuild/build_candidates.ps1', encoding='utf-8').read()
for m in re.finditer(r"Address = '([0-9a-f]{8})'\s+Module = '[^']*'\s+Source = '([^']*)'", t): cat[m.group(1)] = m.group(2)
rb = collections.defaultdict(list)
for l in open(R + '/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8'):
    f = l.rstrip('\n').split('\t')
    if len(f) >= 3: rb[f[0]].append((f[1], f[2]))
t3 = open(R + '/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8').read().lower()
res = set()
for f in glob.glob(R + '/rebuild/candidates/manual/pending/*/RESERVED.tsv'):
    res |= set(re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b', open(f).read().lower()))
nf488 = {os.path.basename(p)[:8] for p in glob.glob(S + '/w22/agentNF512/batches/*/rows/*.cpp')}
def lock(a):
    p = S + '/w22/nflocks/%s/owner' % a
    o = open(p).read().strip() if os.path.exists(p) else 'released'
    return '' if o in ('released', 'NF512') else o
# identifier -> number of landed sources naming it
ids = {}
for r in rows:
    m = re.match(r'\?([A-Za-z_]\w*)@', r['landed_self']); ids[r['address']] = m.group(1) if m else ''
want = set(ids.values()); cnt = collections.Counter()
tok = re.compile(r'[A-Za-z_]\w*')
for a, s in cat.items():
    try: tk = set(tok.findall(open(R + '/rebuild/src/compiled/' + s, encoding='utf-8', errors='replace').read())) & want
    except OSError: continue
    for x in tk: cnt[x] += 1
with open(out, 'w') as o:
    o.write('address\tfamily\tdiff\told_lines\tid_sources\tflags\tsource\n')
    for r in rows:
        a = r['address']; s = cat.get(a, ''); fl = []
        try: src = open(R + '/rebuild/src/compiled/' + s, encoding='utf-8', errors='replace').read()
        except OSError: src = ''; fl.append('NO_SOURCE')
        if re.search(r'#include\s+"\.\./', src) or '/src/compiled/' in src: fl.append('THIN')
        if a in t3 or a.upper() in t3.upper(): fl.append('T3')
        if a in res: fl.append('RESERVED')
        if lock(a): fl.append('LOCK:' + lock(a))
        if a in nf488: fl.append('NF488')
        if 'val' in r['families'].split()[0:2] and 'ret' not in r['families']: fl.append('BYVALUE')
        lines = [x for x in rb.get(r['landed_self'], [])]
        o.write('%s\t%s\t%s\t%s\t%d\t%s\t%s\n' % (a, r['families'], r['diffs'], ','.join('%s<-%s' % x for x in lines), cnt[ids[a]], ','.join(fl), s))
print('rows', len(rows))
