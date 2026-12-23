#!/usr/bin/env python3
"""batch.py [ROW...]: do_row.row over the list tmp/batch.lst (family order), one compile at a time; appends to tmp/batch.tsv, rows that stand there are skipped (restartable)."""
import os, sys, traceback
A = sys.argv[1:]; sys.argv = [os.path.dirname(os.path.abspath(__file__)) + '/do_row.py']
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import do_row as D
O = D.R + '/tmp/batch.tsv'; L = A or open(D.R + '/tmp/batch.lst').read().split(); done = {l.split('\t')[0] for l in open(O)} if os.path.exists(O) and not A else set()
for a in L:
    if a in done: continue
    try: r = D.row(a)
    except Exception as x: r = (a, '-', 'EXC', '', repr(x)[:200] + traceback.format_exc()[-300:].replace('\n', ' | '), 'no')
    open(O, 'a').write('\t'.join(str(x).replace('\n', ' ').replace('\t', ' ') for x in r) + '\n')
