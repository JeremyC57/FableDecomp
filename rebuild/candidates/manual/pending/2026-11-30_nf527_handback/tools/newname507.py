#!/usr/bin/env python3
"""newname507.py (NF507): newname491 + the R506-3 class-scoped census (evidence/REFS_classscoped.tsv, refsx507 over the cen507 cache,
which keeps DEF / UND kinds) answers DEF / UND for a hit whose object is not on disk. newname491.py <batch>: NF491 new-name census for a self-retype batch. For each selfren line (address, old self, new self):
  - self_symbols.tsv: another address whose self is the new spelling -> CONFLICT;
  - another catalog source whose full `// Leaf:` is the new spelling -> CONFLICT;
  - the batch census (work/rs_<b>/REFS.tsv) hits of the new spelling outside the batch: DEF / UND read from any compiled object of that row
    under work/rs_*/wd or work/wd_*; a DEF outside the batch -> CONFLICT; no object on disk -> UNREAD (the symbol cache keeps names only).
Also: INCLUDER - a landed source or test that #includes a batch row's source file (that row belongs to the unit). Writes
batches/<b>/evidence/newname_census.txt."""
import sys, os, re, glob, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
b = sys.argv[1]; B = W + '/batches/' + b
rows = set(open(B + '/rows.txt').read().split())
sren = [l.rstrip('\n').split('\t') for l in open(B + '/selfren.tsv') if l.strip()]
ss = {}
for l in open(R + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8'):
    f = l.rstrip('\n').split('\t')
    if len(f) > 1 and f[1]: ss.setdefault(f[1], []).append(f[0])
cat = {}; tst = {}
t = open(R + '/rebuild/build_candidates.ps1', encoding='utf-8').read()
for m in re.finditer(r"Address = '([0-9a-f]{8})'\s+Module = '[^']*'\s+Source = '([^']*)'(?:\s+TestSource = '([^']*)')?", t):
    cat[m.group(1)] = m.group(2); tst[m.group(1)] = m.group(3) or ''
leaf = {}
for a, s in cat.items():
    try: m = re.search(r'^//\s*Leaf:\s*(\S+)', open(R + '/rebuild/src/compiled/' + s, encoding='utf-8', errors='replace').read(), re.M)
    except OSError: continue
    if m: leaf.setdefault(m.group(1), []).append(a)
refs = {}
p = W + '/work/rs_%s/REFS.tsv' % b
if os.path.exists(p):
    for r in csv.DictReader(open(p), delimiter='\t'): refs[r['symbol']] = [x for x in r['addresses'].split(',') if x]
def objof(a):
    for g in (W + '/work/rs_*/wd/%s/%s/%s/%s.obj', W + '/work/wd_*/%s/%s/%s/%s.obj', W + '/work/ho_*/wd/%s/%s/%s/%s.obj'):
        o = glob.glob(g % (a[:2], a[2:4], a, a))
        if o: return o[0]
    return None
CS = {}
if os.path.exists(B + '/evidence/REFS_classscoped.tsv'):
    for r in csv.DictReader(open(B + '/evidence/REFS_classscoped.tsv'), delimiter='\t'):
        CS[r['symbol']] = ({x for x in r['DEF_outside'].split(',') if x}, {x for x in r['UND_outside'].split(',') if x})
out = []; bad = 0
for a, old, new in sren:
    v = []
    for x in ss.get(new, []):
        if x != a: v.append('CONFLICT self_symbols %s' % x)
    for x in leaf.get(new, []):
        if x != a: v.append('CONFLICT leaf %s' % x)
    for x in refs.get(new, []):
        if x in rows: continue
        o = objof(x)
        if not o and new in CS:
            v.append(('CONFLICT DEF %s (class-scoped census)' if x in CS[new][0] else 'UND %s (class-scoped census)') % x); continue
        if not o: v.append('UNREAD %s' % x); continue
        k = [y.split(' ', 1)[0] for y in nf.ext_syms(o) if y.split(' ', 1)[1] == new]
        v.append(('CONFLICT DEF %s' if 'DEF' in k else 'UND %s') % x)
    bad += any(z.startswith('CONFLICT') for z in v)
    out.append('%s\t%s\t%s' % (a, new, '; '.join(v) or 'clean'))
base = {os.path.basename(cat[a]): a for a in rows if a in cat}
inc = []
for a, s in cat.items():
    for q in (R + '/rebuild/src/compiled/' + s, R + '/rebuild/tests/' + tst.get(a, '')):
        if not q.endswith('.cpp'): continue
        try: txt = open(q, encoding='utf-8', errors='replace').read()
        except OSError: continue
        for m in re.finditer(r'#\s*include\s+"([^"]+\.cpp)"', txt):
            x = base.get(os.path.basename(m.group(1)))
            if x and x != a: inc.append('INCLUDER %s includes %s (%s)' % (a, x, q.split('/rebuild/')[1]))
open(B + '/evidence/newname_census.txt', 'w').write('conflicts=%d of %d; includers=%d\n' % (bad, len(sren), len(inc)) + '\n'.join(out + inc) + '\n')
print('conflicts', bad, 'of', len(sren), 'includers', len(inc))
