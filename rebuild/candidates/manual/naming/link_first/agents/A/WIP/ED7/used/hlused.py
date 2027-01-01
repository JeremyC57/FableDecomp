"""hlused.py OBJDIR HEADOBJDIR ROW.. : functions of the new objects without an address that are reached from the row's own function (references followed), new or not; plus undefined names without an address; 'new' = not in the head object"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
for a in A[2:]:
    n,o=Ob('%s/%s.obj'%(A[0],a)),Ob('%s/%s.obj'%(A[1],a)); own=LEAF.get(a)
    if own not in n.fn: own=next((x for x in n.fn if len(n.code(x)[0])>=5 and compare(n,x,a)[0]=='equal'),None)
    if not own: print('??',a); continue
    R=n.reach(own); R0=set()
    for f,(sc,v,c) in n.fn.items():
        if sc in R and f!=own and not T.get(f): print(a,'no address, reached |%d|'%len(n.code(f)[0]),'old' if f in o.fn else 'NEW',f[:150])
    und=lambda q:{ah(q.sy[i][0]) for k,s in q.sec.items() if not s[0].startswith('.debug') for _,i,_t in s[2] if q.sy[i][2]==0}
    for u in sorted(und(n)): 
        if not T.get(u) and not u.startswith(('__','_')) : print(a,'undefined, no address','old' if u in und(o) else 'NEW',u[:150])
