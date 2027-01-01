"""und.py OBJDIR ROW.. : own function's name and the undefined names that the object needs (debug sections left out)"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
for a in A[1:]:
    n=Ob('%s/%s.obj'%(A[0],a)); own=LEAF.get(a)
    if own not in n.fn: own=next((x for x in n.fn if len(n.code(x)[0])>=5 and compare(n,x,a)[0]=='equal'),None)
    R=n.reach(own)
    u=lambda ks:sorted({n.sy[i][0] for k in ks if not n.sec[k][0].startswith('.debug') for _,i,_t in n.sec[k][2] if n.sy[i][2]==0})
    r=u(R); al=u(n.sec); print('##',a,own)
    for x in al: print('   ','' if x in r else '(unreached)',x,'/'.join(sorted(T.get(ah(x),[])))[:20])
