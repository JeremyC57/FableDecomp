"""reldiff.py KIT : for each row, relocation symbols of the own function HEAD against new text: pairs that differ (need a HAND line)"""
import sys,os,re,json,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; G=os.environ.get('HT',S+'/wt_cb2_g'); K=sys.argv[1]; R=f'{S}/lanes/CB2/r/{K}'
os.environ.setdefault('W',G); os.environ.setdefault('HT',G); rows=sys.argv[2:] or open(R+'/in.txt').read().split(); sys.argv=[sys.argv[0],R+'/cmp']; sys.path.insert(0,S+'/lanes/CB2/tools'); sys.dont_write_bytecode=True
import cmpcopies as C
P_,_=C.CP.pairs(G,os.environ['CENSUS_CACHE'],addrs=set(rows),ent=C.ent); lead=lambda k: k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else k[2])
hand={}
for l in open(R+'/HAND0.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3: hand.setdefault(q[0],{})[C.N(q[1])]=C.N(q[2])
for a in rows:
    h=f'{R}/cmp/{a}.head.obj'; n=f'{R}/e/{a}.obj'
    if not os.path.exists(h) or not os.path.exists(n): print(a,'no object'); continue
    X,Q=C.sect(h),C.sect(n); old=C.N(P_.get(a+'#self') or ''); o=[v for k,v in X.items() if k[1].startswith('.text') and lead(k)==old]
    if not o: print(a,'self not in HEAD object',old); continue
    o=o[0]; m=lambda v:(v[0],v[3],[q[0] for q in v[4]]); c=[(lead(k),v) for k,v in Q.items() if k[1].startswith('.text') and m(v)==m(o)]
    if not c: print(a,'no equal function'); continue
    new=hand.get(a,{}).get(old,old); s=[v for k,v in c if k==new] or [c[0][1]]
    for x,y in zip(o[4],s[0][4]):
        if x[1:]!=y[1:] and hand.get(a,{}).get(x[2])!=y[2]: print(a,x[2],'->',y[2])
