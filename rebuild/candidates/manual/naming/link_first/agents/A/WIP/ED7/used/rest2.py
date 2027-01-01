"""rest2.py OBJDIR HEADOBJDIR ROW.. : copies of the new objects that differ from their home; used = reached from the own function; state in the head object"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
for a in A[2:]:
    n,o=Ob('%s/%s.obj'%(A[0],a)),Ob('%s/%s.obj'%(A[1],a)); own=LEAF.get(a)
    if own not in n.fn: own=next((x for x in n.fn if len(n.code(x)[0])>=5 and compare(n,x,a)[0]=='equal'),None)
    R=n.reach(own) if own else {}
    for f,(sc,v,c) in n.fn.items():
        if not T.get(f): continue
        r={h:compare(n,f,h) for h in T[f]}
        if any(x[0]=='equal' for x in r.values()): continue
        h=sorted(r)[0]; q='absent' if f not in o.fn else 'same bytes as the head' if o.code(f)[0]==n.code(f)[0] else 'other bytes than the head'
        print(a,h,'USED' if sc in R else 'not used',r[h][0],q,f[:100],'|',r[h][1][:160])
