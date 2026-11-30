#!/usr/bin/env python3
"""stayoff506.py <addr...>: lgen505's caller screen (T3_PORT_QUEUE column 2 / unit column, Codex reserved, open claims, a lock not ours,
research HOLDS.tsv, thin, included by another landed source / test) for any address list; prints one line per address."""
import sys, os, importlib.util
T = os.path.dirname(os.path.abspath(__file__)); sys.argv = [sys.argv[0], 'none'] + sys.argv[1:]
src = open(T + '/lgen505.py').read().split('\nif A[1] == "plan":')[0]
g = {'__file__': T + '/lgen505.py'}; exec(compile(src, 'lgen505', 'exec'), g)
why = g['screen'](g['cat']())
for a in sys.argv[2:]: print(a, ' '.join(why(a)) or 'CLEAR')
