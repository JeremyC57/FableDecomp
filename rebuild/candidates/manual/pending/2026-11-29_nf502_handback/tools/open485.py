#!/usr/bin/env python3
"""open485.py <status.tsv> <trk_rec.json> <classified.tsv>: which NF481 STATUS lines are still open at HEAD (fresh tracker record).
Prints caller target spelling status_now tier pdb_now pdb_then still_open (the caller still binds the wrong spelling)."""
import sys, json, csv, re
st = list(csv.reader(open(sys.argv[1]), delimiter='\t'))[1:]
rec = json.load(open(sys.argv[2]))
cl = {}
for l in list(csv.reader(open(sys.argv[3]), delimiter='\t'))[1:]: cl[(l[0], l[2], l[6][:160])] = l
want = set(sys.argv[4].split(',')) if len(sys.argv) > 4 else None
print('caller\ttarget\tspelling\tstatus_now\ttier\tpdb_same\tstill_open\tnf481_status\tnote')
for c, t, sp, s481, note in st:
    if want and s481 not in want: continue
    r = rec.get(t, {}); sps = r.get('spellings', '')
    full = next((l for k, l in cl.items() if k[0] == c and k[1] == t and k[2] == sp[:160]), None)
    pfull = full[7] if full else ''
    open_ = 'y' if any(sp[:150] in part and c in part for part in sps.split(' || ')) else 'n'
    print('\t'.join([c, t, sp[:120], r.get('status', '-'), r.get('tier', '-'), 'y' if r.get('pdb_spelling') == pfull else 'n', open_, s481, note[:80]]))
