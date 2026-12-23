"""which retail table each object's own table is: from the code that stores the table's address (uses.py), cached"""
from common import *
import uses as U, vft_census as VC
_p=ME+'refs.pkl'
if __name__=='__main__':
    objs=U.setup(LP+'obj',LP+'rows.tsv',LP+'self.tsv',EXE,None); T={t['table'] for t in R(ME+'TABLES.tsv')}
    D=C.defaultdict(set); need=sorted({q['object'] for q in R(O+'vft/vft_copies.tsv') if q['table'] in T})
    for o in need:
        for nm,t,kind,ob in VC.refs(o): D[(nm,o)].add(t)
    pickle.dump(dict(D),open(_p,'wb')); print(len(need),len(D),C.Counter(len(v) for v in D.values()))
else: REFS=pickle.load(open(_p,'rb')) if os.path.exists(_p) else {}
