#!/usr/bin/env python3
"""pick_pilot.py <GEN_ALL.tsv> <DECLARED.tsv> <out.txt> <seed>: the item 1 pilot, frozen before any compile: every CGameScriptInterface
address (21), then 29 others, one per class, classes and addresses drawn with random.Random(seed) from the open made-up-class rows
(DONE_AT_HEAD excluded). The draw ignores the generator verdict (the pilot measures the generator on its whole family)."""
import sys, csv, random, collections
g = {r['address']: r for r in csv.DictReader(open(sys.argv[1]), delimiter='\t')}
d = {r['address']: r for r in csv.DictReader(open(sys.argv[2]), delimiter='\t')}
rnd = random.Random(int(sys.argv[4]))
first = sorted(a for a in d if d[a]['class'] == 'CGameScriptInterface')
by = collections.defaultdict(list)
for a in sorted(d):
    if a in first or g[a]['reason'] == 'DONE_AT_HEAD': continue
    by[d[a]['class']].append(a)
cls = sorted(by); rnd.shuffle(cls)
rest = [rnd.choice(by[c]) for c in cls[:29]]
open(sys.argv[3], 'w').write('\n'.join(first + rest) + '\n')
print(len(first), len(rest))
