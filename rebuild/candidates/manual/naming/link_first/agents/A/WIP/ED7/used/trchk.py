"""trchk.py OBJDIR ROW.. : own function and every homed function of a trial object against Fable.exe, beside the object of the head"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
for a in A[1:]:
    n,o=Ob('%s/%s.obj'%(A[0],a)),Ob(OD+'/%s.obj'%a); g=lambda q:{f:{h:compare(q,f,h) for h in T.get(f,())} for f in q.fn}; x,y=g(n),g(o)
    w=lambda r:('-' if not r else 'equal' if any(v[0]=='equal' for v in r.values()) else min(v[0] for v in r.values()))
    print('##',a,'own',LEAF.get(a,'?')[:60],w(x.get(LEAF.get(a),{})),{k:sum(w(v)==k for v in x.values()) for k in('equal','differs','unknown','-')})
    for f in sorted(set(x)|set(y)):
        p,q=w(y[f]) if f in y else 'absent',w(x[f]) if f in x else 'absent'
        if (p!=q and not {p,q}<={'-','absent'}) or (q in('differs','unknown')): print('   ',p,'->',q,f[:110],next(iter(x.get(f,{}).values()),('',''))[1][:140])
