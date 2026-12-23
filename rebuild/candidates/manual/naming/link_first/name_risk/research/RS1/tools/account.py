"""account.py: which input line an accepted edit closes. A line of SLOTS.tsv is closed when its row proves and the slot at its offset is now right (or the
row no longer writes that table); a table of TABLES.tsv is closed when every object that had a wrong copy of it proves with the table right or gone."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from judge import *; import pickle
R = pickle.load(open(ME + '/work/prove.pkl', 'rb')); P = pickle.load(open(ME + '/work/plan.pkl', 'rb')); SL = rd(ME + '/SLOTS.tsv'); TB = rd(ME + '/TABLES.tsv')
OK = {o for o, v in R.items() if not judge(o, v)}
def closed(s):
    if s['object'] not in OK: return False
    for t, st, w, *b in R[s['object']]['tables']:
        if t == s['table']: return st in ('right', 'not emitted') or st == 'improved' and int(s['offset'], 16) // 4 not in b[0]
    return False
CL = [closed(s) for s in SL]
CP = [c for c in rd(S + '/lanes/LK2/out4/vft/vft_copies.tsv') if c['table'] in {t['table'] for t in TB} and c['verdict'] != 'right']
def tstate():
    r = {}
    by = collections.defaultdict(list)
    for c in CP: by[c['table']].append(c['object'])
    for t in TB:
        n = t['table']; ob = by[n]; g = [o for o in ob if o in OK and any(x[0] == n and x[1] in ('right', 'not emitted') for x in R[o]['tables'])]
        r[n] = (len(ob), len(g), [o for o in ob if o not in g])
    return r
if __name__ == '__main__':
    print('edited rows', len(R), 'proven', len(OK)); print('slots closed', sum(CL), 'of', len(SL)); T = tstate()
    print('tables', collections.Counter('closed' if a and a == g else 'no wrong copy' if not a else 'part' if g else 'open' for a, g, _ in T.values()))
    L = collections.Counter((s['object'], s['table'][4:44]) for s, c in zip(SL, CL) if not c); print(sum(L.values()), L.most_common(45))
