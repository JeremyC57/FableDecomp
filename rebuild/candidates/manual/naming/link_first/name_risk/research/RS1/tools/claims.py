"""claims.py: who holds a row. The newest line of an address in COORDINATION_CLAIMS.tsv (work/claims.tsv, from origin/FullDecomp) wins; items are comma lists."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base import *
def held():
    H = {}
    for l in open(ME + '/work/claims.tsv', encoding='utf-8'):
        q = l.rstrip('\n').split('\t')
        if len(q) < 5 or q[0] == 'date': continue
        for x in q[2].split(','):
            m = re.fullmatch(r'\s*(?:0x)?([0-9A-Fa-f]{8})\s*', x)
            if m: H[m.group(1).lower()] = (q[1], q[4], q[5] if len(q) > 5 else '')
    return {a: v for a, v in H.items() if v[1] == 'claimed'}
if __name__ == '__main__':
    import pickle
    H = held(); P = pickle.load(open(ME + '/work/plan.pkl', 'rb')); T = [o for o, (l, n) in P.items() if l]; print(len(H), 'held; edited rows', len(T), 'held of them', sum(o in H for o in T))
    print(collections.Counter((H[o][0], H[o][2][:60]) for o in T if o in H).most_common(20)); print([(o, H[o][0], H[o][2][:50]) for o in P if o in H][:40])
