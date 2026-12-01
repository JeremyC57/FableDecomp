#!/usr/bin/env python3
"""pick491.py <rank rows.tsv> <hdrdecl.tsv|-> <out.tsv> <family regex>: NF568 wave candidates (no compiles). pilotpick489 plus:
  - TYPES_ONLY rows whose EVERY differing position's family matches <family regex> (one position or several);
  - the row's current self_symbols.tsv symbol must still equal landed_self (SELF_EDIT_CLASSES is a snapshot; STALE rows drop);
  - stay-off flags: THIN / Option S includer, T3, RESERVED, LOCK:<owner>, NF490 (any $S/w22/agentNF490/batches/*/rows/ row), BYVALUE;
  - OLDPDB: the old spelling is itself a name in a PDB set (egor / fablewin / egod carved): hold, ruling;
  - NEWNOTPDB: the new spelling is in no PDB set (should not happen for signature_unique both);
  - HDR:<verdict> from hdrdecl491 (HEADER = a header edit; UNKNOWN_* = not cleared);
  - INCL: another landed source or test #includes this row's source file.
Columns: address n_diff positions diffs old new old_table_lines id_sources flags source."""
import sys, os, re, csv, glob, collections
R = '/home/user/FableDecomp'; S = os.environ['S']
rk, hd, out, famre = sys.argv[1:5]
fre = re.compile(famre)
rows = [r for r in csv.DictReader(open(rk), delimiter='\t') if r['class'] == 'TYPES_ONLY' and r['families']
        and all(fre.fullmatch(f.strip()) for f in r['families'].split('|'))]
hv = {}
if hd != '-' and os.path.exists(hd):
    for r in csv.DictReader(open(hd), delimiter='\t'): hv[r['address']] = r['verdict']
cur = {}
for l in open(R + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8'):
    f = l.rstrip('\n').split('\t')
    if len(f) > 1: cur[f[0]] = f[1]
cat = {}; tst = {}
t = open(R + '/rebuild/build_candidates.ps1', encoding='utf-8').read()
for m in re.finditer(r"Address = '([0-9a-f]{8})'\s+Module = '[^']*'\s+Source = '([^']*)'(?:\s+TestSource = '([^']*)')?", t):
    cat[m.group(1)] = m.group(2); tst[m.group(1)] = m.group(3) or ''
rb = collections.defaultdict(list)
for l in open(R + '/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8'):
    f = l.rstrip('\n').split('\t')
    if len(f) >= 3: rb[f[0]].append((f[1], f[2]))
pdb = set()
for fn in ('egor_pdb_names.tsv', 'fablewin_pdb_names.tsv'):
    for l in open(R + '/ghidra_out/' + fn, encoding='utf-8', errors='replace'):
        f = l.rstrip('\n').split('\t')
        if len(f) > 1: pdb.add(f[1])
for l in open(R + '/ghidra_out/egod_carved_names.tsv', encoding='utf-8', errors='replace'):
    if not l.startswith('#'): pdb.add(l.split('\t')[0])
t3 = open(R + '/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8').read().lower()
res = set()
for f in glob.glob(R + '/rebuild/candidates/manual/pending/*/RESERVED.tsv'):
    res |= set(re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b', open(f).read().lower()))
nf490 = {os.path.basename(p)[:8] for p in glob.glob(S + '/w22/agentNF490/batches/*/rows/*.cpp')}
def lock(a):
    p = S + '/w22/nflocks/%s/owner' % a
    o = open(p).read().strip() if os.path.exists(p) else 'released'
    return '' if o in ('released', 'NF568') else o
ids = {}
for r in rows:
    m = re.match(r'\?([A-Za-z_]\w*)@', r['landed_self']); ids[r['address']] = m.group(1) if m else ''
want = set(ids.values()); cnt = collections.Counter(); incl = collections.Counter()
tok = re.compile(r'[A-Za-z_]\w*')
base = {os.path.basename(s): a for a, s in cat.items()}
for a, s in cat.items():
    for p in (R + '/rebuild/src/compiled/' + s, R + '/rebuild/tests/' + tst.get(a, '')):
        if not p.endswith('.cpp'): continue
        try: txt = open(p, encoding='utf-8', errors='replace').read()
        except OSError: continue
        if p.endswith(s):
            for x in set(tok.findall(txt)) & want: cnt[x] += 1
        for m in re.finditer(r'#\s*include\s+"([^"]+\.cpp)"', txt):
            b = base.get(os.path.basename(m.group(1)))
            if b and b != a: incl[b] += 1
n = 0
with open(out, 'w') as o:
    o.write('address\tn_diff\tpositions\tdiffs\told\tnew\told_table_lines\tid_sources\tflags\tsource\n')
    for r in rows:
        a = r['address']; s = cat.get(a, ''); fl = []
        if cur.get(a) != r['landed_self']: continue
        try: src = open(R + '/rebuild/src/compiled/' + s, encoding='utf-8', errors='replace').read()
        except OSError: src = ''; fl.append('NO_SOURCE')
        if re.search(r'#include\s+"[^"]*\.cpp"', src) or '/src/compiled/' in src: fl.append('THIN')
        if incl[a]: fl.append('INCL')
        if a in t3: fl.append('T3')
        if a in res: fl.append('RESERVED')
        if lock(a): fl.append('LOCK:' + lock(a))
        if a in nf490: fl.append('NF490')
        if r['landed_self'] in pdb: fl.append('OLDPDB')
        if r['pdb_candidate'] not in pdb: fl.append('NEWNOTPDB')
        if hv.get(a) and hv[a] not in ('CLEAN_NOHDR', 'CLEAN_PARSED', 'CLEAN_STUB', 'CLEAN_TEXT'): fl.append('HDR:' + hv[a])
        if not hv.get(a): fl.append('HDR:unscanned')
        pos = ','.join(re.findall(r'(?:^| ; )(p\d+|ret):', r['diffs']))
        lines = rb.get(r['landed_self'], [])
        o.write('\t'.join([a, r['n_diff'], pos, r['diffs'], r['landed_self'], r['pdb_candidate'],
                           ','.join('%s<-%s' % x for x in lines), str(cnt[ids[a]]), ','.join(fl), s]) + '\n'); n += 1
print('candidates', n)
