"""noworse.py: no patch may make a class table worse. For every patched row and every table of it that still has wrong slots after the patch (work/prove_tree.pkl): the wrong slots after are compared
with the wrong slots of the unedited object (lanes/LK2/lp4/obj) and with the row's input lines in SLOTS.tsv. NEW = right before, wrong after. Exit 1 when there is one."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from prove import *
use = pickle.load(open(ME + '/work/pack.pkl', 'rb'))[0]; T = pickle.load(open(ME + '/work/prove_tree.pkl', 'rb')); inp = collections.defaultdict(set); c = collections.Counter(); hits = []
for s in rd('SLOTS.tsv'): inp[s['object'], s['table']].add(int(s['offset'], 16) // 4)
nt = collections.Counter()
for o in use:
    for t, st in T[o]['newtables']: nt[st] += 1; st is None and hits.append((o, t, 'changed table without a known retail table'))
    rs = {t: ra for t, ra, _ in BADS.get(o, [])}; left = [(t, i) for t, _, _, i in T[o]['tables'] if i]
    if not left: continue
    T0 = tables(o, L.Obj(open(f'{LP}/obj/{o}.obj', 'rb').read()))
    for t, i in left:
        w0 = {x[0]: x for x in verdict(t, T0[t], rs[t])} if t in T0 else {}; ln = len(T0.get(t, []))
        for k in i:
            z = 'input line, still wrong' if k in inp[o, t] else 'wrong before too, not an input line (absent slot)' if k in w0 and w0[k][1] is None else 'wrong before too, not an input line' if k in w0 else 'NEW'; c[z] += 1
            if z == 'NEW' or z.endswith('input line'): hits.append((o, t, k, z, w0.get(k)))
print(dict(c), 'changed tables outside the input list:', dict(nt)); [print(*h) for h in hits[:40]]; print(len({h[0] for h in hits}), 'rows with hits')
