"""fnsame.py OUT ROW=NEWNAME...: compile HEAD and new text; own function under its new name against the HEAD bytes and relocation places"""
import sys,os
sys.argv,args=[sys.argv[0],sys.argv[1]],sys.argv[2:]
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import cmpcopies as C
P_,_=C.CP.pairs((os.environ.get('HT') or C.W+'_h'),os.environ['CENSUS_CACHE'],ent=C.ent)
lead=lambda k: k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else k[2])
for x in args:
    a,_,nn=x.partition('='); h,n=C.cc(a,'head'),C.cc(a,'new')
    if not h or not n: continue
    H,Q=C.sect(h),C.sect(n); old=P_.get(a+'#self')
    f=lambda D,s:[v for k,v in D.items() if k[1].startswith('.text') and lead(k)==C.N(s or '')]
    o,w=f(H,old),f(Q,nn or old)
    if not o or not w: print(a,'MISSING','head' if not o else '', 'new' if not w else '',[lead(k) for k in Q if k[1].startswith('.text')][:12]); continue
    o,w=o[0],w[0]; m=lambda v:(v[0],[r[0] for r in v[4]])
    b=o[3]==w[3] and m(o)==m(w)
    print(a,'SAME' if b else 'DIFF',o[0],w[0]);
    for p,q in zip(o[4],w[4]):
        if p!=q: print('    ',hex(p[0]),p[2],'->',q[2])
    for k in Q:
        if k not in H and k[1]!='.debug$S': print('    NEW',k[1],lead(k),Q[k][0])
    for k in H:
        if k not in Q and k[1]!='.debug$S': print('    GONE',k[1],lead(k),H[k][0])
