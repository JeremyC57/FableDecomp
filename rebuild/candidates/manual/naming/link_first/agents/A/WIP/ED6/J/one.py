"""one.py SRCDIR OUTDIR ROWS.. : compiles trial sources at the flags of the head and compares every function of old and new object with Fable.exe"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); import scan; from scan import *; import subprocess
os.makedirs(A[1],exist_ok=True)
for a in A[2:]:
    env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],C32X_TOOLSET=C()[a].get('Compiler','')); r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',os.path.abspath(A[0]+'/%s.cpp'%a),os.path.abspath(A[1]+'/%s.obj'%a)]+flags(a),cwd=W,capture_output=True,text=True,env=env)
    if r.returncode: print(a,r.stdout[-900:]); continue
    o,q=Ob(L7+'w/used/obj/%s.obj'%a),Ob(A[1]+'/%s.obj'%a); own=LEAF.get(a)
    def st(o,n):
        H=sorted(T.get(n,())); 
        if n not in o.fn: return '-'
        R=[compare(o,n,h) for h in H]; return 'no home' if not R else 'equal' if any(x[0]=='equal' for x in R) else R[0][0]+' '+R[0][1][:150]
    print('==',a,'own',own,st(o,own),'->',st(q,own))
    for n in sorted(set(o.fn)|set(q.fn)):
        x,y=st(o,n),st(q,n)
        if x!=y or (y not in('equal','no home','-')): print('  ',n[:110],'|',x,'->',y)
