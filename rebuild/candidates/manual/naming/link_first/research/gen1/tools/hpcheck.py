# hpcheck.py KIT : kit rows (FILES.tsv) + HAND owners/targets: in head_pairs "miss"? '#self' present?
import sys, json, re, os
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; k = sys.argv[1]
d = json.load(open('%s/gen1/kitwork/%s/_work/head_pairs.json' % (S, k))); miss = set(d['miss']); pairs = d['pairs']
rows = [re.search(r'_([0-9a-f]{8})\.cpp', l).group(1) for l in open('%s/codex_review/kits/%s/FILES.tsv' % (S, k)) if re.search(r'_([0-9a-f]{8})\.cpp', l)]
HP = '%s/gen1/kitwork/%s/HAND.tsv' % (S, k)
hand = set()
for l in (open(HP).read().splitlines()[1:] if os.path.exists(HP) else []):
    f = l.split('\t'); hand |= {f[0], f[3]} if len(f) > 3 else set()
bad = []
for a in rows: 
    if a in miss: bad.append(a + ' row MISS')
    if a + '#self' not in pairs: bad.append(a + ' row no #self')
for a in hand - set(rows):
    if a in miss: bad.append(a + ' binder/target MISS')
print(k, 'rows', len(rows), 'hand', len(hand), 'BAD' if bad else 'OK', '; '.join(bad))
