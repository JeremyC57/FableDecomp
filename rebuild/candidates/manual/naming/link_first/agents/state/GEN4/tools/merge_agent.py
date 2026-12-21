#!/usr/bin/env python3
"""merge_agent.py SRC TAG : GEN4. Replace/append the rows of a chain's AGENT_ROWS.tsv (SRC) into $S/gen4/AGENT_ROWS.tsv with an evidence prefix TAG."""
import os, sys
G = os.environ['S'] + '/gen4'; src, tag = sys.argv[1], sys.argv[2]
cur = [l.rstrip('\n').split('\t') for l in open(G + '/AGENT_ROWS.tsv')]
new = [l.rstrip('\n').split('\t') for l in open(src)][1:]
for x in new: x[4] = tag + ': ' + x[4]
have = {x[0] for x in new}; body = [x for x in cur[1:] if x[0] not in have] + new
open(G + '/AGENT_ROWS.tsv', 'w').write('\n'.join('\t'.join(x) for x in [cur[0]] + body) + '\n'); print('merged', len(new), 'total', len(body))
