#!/usr/bin/env python3
"""trackdiff482.py <head rec.json> <sandbox rec.json> <out.tsv>: every address whose tracker record (status, tier, pdb_spelling,
self_leaf, spellings) differs between the HEAD run and the sandbox dry run (GOTCHAS nf438: diff the full rec, not OPEN.tsv)."""
import json, sys
h, n = json.load(open(sys.argv[1])), json.load(open(sys.argv[2])); out = ['address\tstatus_head\tstatus_new\ttier_head\ttier_new\tchanged_fields']
for a in sorted(set(h) | set(n)):
    x, y = h.get(a, {}), n.get(a, {})
    ch = [k for k in ('status', 'tier', 'pdb_spelling', 'self_leaf', 'spellings') if x.get(k) != y.get(k)]
    if ch: out.append('\t'.join([a, str(x.get('status')), str(y.get('status')), str(x.get('tier')), str(y.get('tier')), ','.join(ch)]))
open(sys.argv[3], 'w').write('\n'.join(out) + '\n'); print('\n'.join(out))
