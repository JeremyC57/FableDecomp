#!/usr/bin/env python3
"""pick_pilot7.py <GEN_ALL.tsv> <out.txt> <seed> <n>: HP7 item 2 pilot, frozen before any compile: the HEADER_NOT_INCLUDED rows of HP6's
GEN_ALL (the row models a class whose shared header declares the member), CScriptThing excluded (item 1's unit), one address per class,
<n> classes, classes and addresses drawn with random.Random(seed). Rows whose lock another agent holds are skipped (redrawn in order).
The draw ignores every later verdict (the pilot measures the generator on its whole family)."""
import sys, csv, random, collections, os
g = [r for r in csv.DictReader(open(sys.argv[1]), delimiter='\t') if r['reason'] == 'HEADER_NOT_INCLUDED' and r['class'] != 'CScriptThing']
rnd = random.Random(int(sys.argv[3])); n = int(sys.argv[4]); L = os.environ['S'] + '/w22/nflocks'
def held(a):
    try: o = open(f'{L}/{a}/owner').read().strip()
    except OSError: return False
    return o not in ('released', 'HP8')
by = collections.defaultdict(list)
for r in g: by[r['class']].append(r['address'])
cls = sorted(by); rnd.shuffle(cls); out = []
for c in cls:
    cand = [a for a in sorted(by[c]) if not held(a)]
    if not cand: continue
    out.append(rnd.choice(cand))
    if len(out) == n: break
open(sys.argv[2], 'w').write('\n'.join(out) + '\n'); print(len(out), 'of', len(g), 'rows,', len(by), 'classes')
