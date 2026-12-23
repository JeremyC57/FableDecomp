"""ub1.py OBJ OUT HEADOBJ : usedbytes for one trial object"""
import sys,re; sys.argv,A=[sys.argv[0]],sys.argv[1:]
src=open('LANEROOT/p9_b4/tools/usedbytes.py').read().split('st=lk=n=0')[0]; exec(src)
for c,(h,u) in sorted(neq(A[1]).items()):
    x=body(A[0],c); y=body(A[2],c); print(h,'used' if u else 'unused','same' if x==y else 'NEW' if y is None else 'CHANGED %s %s v %d'%(x[0]==y[0],len(y[0]),len(x[0])),c[:80])
    if x!=y and y: print('  head',[r[2][:70] for r in y[1]]); print('  new ',[r[2][:70] for r in x[1]])
