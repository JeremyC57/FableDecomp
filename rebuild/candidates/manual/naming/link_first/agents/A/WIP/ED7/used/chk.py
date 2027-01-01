"""chk.py NEWDIR HEADDIR HOME ROW.. : own function (any name that is equal at the row's address), its state at the head, the copy of HOME, and other copies that changed state"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
def st(o,a): return {(f,h):compare(o,f,h)[0] for f in o.fn for h in T.get(f,())}
for a in A[3:]:
    n=Ob(A[0]+'/%s.obj'%a); h=Ob(A[1]+'/%s.obj'%a); N,H=st(n,a),st(h,a); own=[(f[:50],N[f,x],H.get((f,x))) for f,x in N if x==a]; print(a,'own',own or (LEAF.get(a),'no name')); ho=A[2]; print('   home copy',[(N[k],H.get(k),k[0][:60]) for k in N if k[1]==ho]); print('   changed',[(k[1],H.get(k),N[k],k[0][:60]) for k in N if N[k]!=H.get(k) and k[1]!=ho][:8],'gone',[(k[1],k[0][:50]) for k in H if k not in N][:5])
    b=lambda o,f:(bytes(o.code(f)[0]),[(x[0],x[1][0]) for x in o.code(f)[1]])
    print('   other bytes, still not equal',[(k[1],N[k],k[0][:70]) for k in N if k in H and N[k]!='equal' and b(n,k[0])!=b(h,k[0])][:8])
    nl=set(n.fn)-set(h.fn); print('   new functions',[x[:70] for x in nl][:6])
