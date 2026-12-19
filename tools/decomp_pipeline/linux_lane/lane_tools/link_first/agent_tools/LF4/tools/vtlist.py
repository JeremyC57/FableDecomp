# vtlist.py TYPENAME LO HI : list retail and debug (egor/fwin) vtable slots LO..HI side by side for an RTTI type (offset 0)
import sys, os; sys.path.insert(0, os.path.dirname(__file__))
import slotname as s
R = s.PE(s.EX['retail']); D = {k: s.PE(s.EX[k]) for k in ('egor', 'fwin')}; N = {k: s.names(k) for k in D}
tn = sys.argv[1]; lo, hi = int(sys.argv[2]), int(sys.argv[3])
rv = [vt for vt, t, o in R.vtables if t == tn and o == 0][0]; rs = R.slots(rv)
man = {}
for l in open(s.S + '/wt_lf4/rebuild/manifest/functions.tsv'):
    q = l.split('\t')
    if len(q) > 2 and q[0] != 'address': man[int(q[0], 16)] = q[1]
dv = {k: [vt for vt, t, o in D[k].vtables if t == tn and o == 0][0] for k in D}
for i in range(lo, hi + 1):
    row = [f'{i:3d}', f'{rs[i]:08x} {man.get(rs[i], "")[:45]:45s}' if i < len(rs) else '-']
    for k in D:
        sl = D[k].slots(dv[k]); row.append(N[k].get(D[k].follow(sl[i]), '?')[:55] if i < len(sl) else '-')
    print(' | '.join(row))
