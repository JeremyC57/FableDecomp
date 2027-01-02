"""one.py SRCDIR OUTDIR ROWS.. : compiles trial sources at the flags of the head and compares every function of old and new object with Fable.exe"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); import scan; from scan import *; import subprocess
os.makedirs(A[1],exist_ok=True)
for a in A[2:]:
    env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],C32X_TOOLSET=C()[a].get('Compiler','')); r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',os.path.abspath(A[0]+'/%s.cpp'%a),os.path.abspath(A[1]+'/%s.obj'%a)]+flags(a),cwd=W,capture_output=True,text=True,env=env)
    if r.returncode: print(a,r.stdout[-900:]); continue
    p=S+'/lanes/LK2/lp5/obj/%s.obj'%a; p=p if os.path.exists(p) else L7+'w/used/obj/%s.obj'%a; o,q=Ob(p),Ob(A[1]+'/%s.obj'%a); own=LEAF.get(a)
    def raw(o,n):
        d,R=o.code(n)[:2]; return d,[(x,ah(y[0]),t) for x,y,t in R]
    df=[n for n in set(o.fn)&set(q.fn) if raw(o,n)!=raw(q,n)]; print('ROW',a,'same' if set(o.fn)==set(q.fn) and not df else 'changed: %d functions, %d gone, %d new'%(len(df),len(set(o.fn)-set(q.fn)),len(set(q.fn)-set(o.fn))),flush=True)
    def st(o,n):
        H=sorted(T.get(n,())); 
        if n not in o.fn: return '-'
        R=[compare(o,n,h) for h in H]; return 'no home' if not R else 'equal' if any(x[0]=='equal' for x in R) else R[0][0]+' '+R[0][1][:150]
    print('==',a,'own',own,st(o,own),'->',st(q,own))
    for n in sorted(set(o.fn)|set(q.fn)):
        x,y=st(o,n),st(q,n)
        if x!=y or (y not in('equal','no home','-')): print('  ',n[:110],'|',x,'->',y)
