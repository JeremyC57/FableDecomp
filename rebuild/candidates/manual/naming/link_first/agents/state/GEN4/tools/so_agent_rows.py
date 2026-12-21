#!/usr/bin/env python3
"""so_agent_rows.py : GEN4. Appends the self-only routed rows (so/SO_AGENT.tsv; main 2026-12-21 rulings a-c) to $S/gen4/AGENT_ROWS.tsv
(GEN3's AGENT_ROWS columns). Routes: tinst (caller spelling is a template / std instance; LF22 generator runs), map_P1-P3 -> PB1 (a P1-P3 /
LIB name in out_d1bddab846, a source under the map ruling), map_cand (CAND-tier only: agents), pdb_evidence -> PB1 (PDB / header class
token, possible free real name, PDB-set proposal). Idempotent: rows already present are replaced."""
import os, csv, collections
S = os.environ['S']; G = S + '/gen4'
ev = {r['address']: r for r in csv.DictReader(open(G + '/EVIDENCE_NEWMAP.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)}
so = {r['address']: r for r in csv.DictReader(open(G + '/so/SO_CANDS.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)} if False else {}
new = []
for r in csv.DictReader(open(G + '/so/SO_AGENT.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
    a, why, e = r['address'], r['reason'], r['evidence']; m = ev[a]['map'].split('|'); tier = m[1] if len(m) > 1 else ''
    if why.startswith('caller spelling'): route = 'tinst'
    elif why.startswith('map'): route = ('map_%s (PB1)' % tier) if tier in ('P1', 'P1a', 'P2', 'P3', 'LIB') else 'map_cand (agents)'
    else: route = 'pdb_evidence (PB1)'
    if route == 'tinst' and tier in ('P1', 'P1a', 'P2', 'P3', 'LIB'): route = 'tinst; map_%s (PB1)' % tier
    new.append([a, ev[a]['self'], route, '-', 'GEN4 self-only review (collision, caller spelling(s) %s): %s' % (ev[a]['binder_spellings'][:200], e[:600]), '', m[0] if tier not in ('', 'OPEN') else ''])
cur = [l.rstrip('\n').split('\t') for l in open(G + '/AGENT_ROWS.tsv')]
hdr, body = cur[0], [x for x in cur[1:] if x and x[0] not in {n[0] for n in new} and not (len(x) > 4 and x[4].startswith('GEN4 self-only review'))]
with open(G + '/AGENT_ROWS.tsv', 'w') as f:
    f.write('\t'.join(hdr) + '\n')
    for x in body + new: f.write('\t'.join(c.replace('\t', ' ') for c in x) + '\n')
print('appended', len(new), collections.Counter(n[2] for n in new).most_common())
