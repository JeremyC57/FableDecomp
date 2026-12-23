"""judge.py: one verdict per proven row (prove.pkl). '' = proven; else the first reason."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base import *; import pickle
RIGHT = {(c['table'], c['object']) for c in rd(S + '/lanes/LK2/out4/vft/vft_copies.tsv') if c['verdict'] == 'right'}
BEFORE = pickle.load(open(ME + '/work/before.pkl', 'rb'))                          # (row, table) -> slots wrong in the unedited object (noworse.py's rule: a patch adds no wrong slot)
STEP6 = dict(l.rstrip('\n').split('\t') for l in open(ME + '/work/step6_stop.tsv'))        # rows gate step 6 refuses: a table gets better but not right (gate6class.py)
def judge(o, v):
    if v['compiled'] != 'yes': return 'cl: ' + v['why'].split(' : ', 1)[-1]
    if v['code'] != 'equal': return 'code: ' + v['code']
    for t, st, w, *_ in v['tables']:
        if st == 'wrong': return f'table {t}: {w}'
        if st == 'not emitted' and not t.startswith('??_7CPredicateBase@NScript'): return f'table {t} is no longer in the object'
    for t, st, w, i in (x for x in v['tables'] if len(x) > 3):
        g = sorted(set(i) - BEFORE.get((o, t), set()))
        if g: return f'table {t} gains wrong slots {g} that the unedited row does not have'
    for t, st in v['newtables']:
        if st == 'wrong' or (t, o) in RIGHT and st != 'right': return f'table {t} was right and changed'
    for n, k, x in v['copies']:
        if x not in ('equal', 'no address known'): return f'copy {k}: {n}: {x}'
    return 'gate step 6 stops, the table gets better but not right: ' + STEP6[o] if o in STEP6 else ''
