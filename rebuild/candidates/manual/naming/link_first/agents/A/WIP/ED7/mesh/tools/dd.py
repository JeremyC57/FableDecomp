from bis2 import *
qp,qb=split(Q); CQ=chunks(qb); no=lambda c: re.sub(r'\s+','',re.sub(r'//.*','',c))
key=lambda c: (re.search(r'(\w+::~?[\w=*+!<>\[\]-]+\([^)]*\)\s*(?:const)?)',re.sub(r'//.*','',c)) or [None,no(c)[:60]])[1]
ku={re.sub(r'\s+','',key(c)):c for c in C}; kq={re.sub(r'\s+','',key(c)):c for c in CQ}
print('order 6240:',[k.split('(')[0] for k in kq]); print('only 6240:',[k for k in kq if k not in ku]); print('only unit:',[k[:90] for k in ku if k not in kq])
for k in kq:
    if k in ku and no(ku[k])!=no(kq[k]): print('--- DIFF',k[:80]); print('UNIT',ku[k][:900]); print('6240',kq[k][:900])
