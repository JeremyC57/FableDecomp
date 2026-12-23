# hdrreach.py KIT.. : before a build, which landed rows does the kit's headers.patch reach (preprocessed text differs from HEAD's)? Runs lane_merge/equiv_check.py on the includers only. Read-only for wt2.
# Rows of the kit are left out. Trees go to a temporary folder. wt2 must hold a full include tree (any state: HEAD's headers come from git).
import os,re,subprocess,sys,tempfile,shutil
B='LANEROOT/p9_b7/'; W=os.environ['W']; SP='SCRATCH'
def names(t): return {os.path.basename(x) for x in re.findall(r'(?m)^\s*#\s*include\s*["<]([^">]+)',t)}
D=tempfile.mkdtemp(prefix='reach_',dir=SP); subprocess.run('git -C %s archive HEAD rebuild/include rebuild/src/compiled rebuild/tests | tar -x -C %s'%(W,D) if False else 'git -C %s archive HEAD rebuild/include | tar -x -C %s'%(W,D),shell=True,check=True)
I=D+'/rebuild/include'; inc={}
for r,_,fs in os.walk(I):
    for f in fs: inc.setdefault(f,set()).update(names(open(r+'/'+f,errors='replace').read()))
C={}
for top in ('src/compiled','tests'):
    for r,_,fs in os.walk(W+'/rebuild/'+top):
        for f in fs:
            if f.endswith('.cpp'): C[f]=names(open(r+'/'+f,errors='replace').read())
for k in sys.argv[1:]:
    own={f[:8] for f in os.listdir(B+k+'/p')}; X={f for f in C if re.search(r'_([0-9a-f]{8})\.cpp$',f) and f[-12:-4] in own}
    Z=sorted({f[:-4][-8:] for f,v in C.items() if v&X and not f.endswith('_test.cpp')}-own); print(k,'rows that include a row file of the kit and are not in it:',len(Z),' '.join(Z[:40]))
    p=B+k+'/headers.patch'
    if not os.path.exists(p) or not os.path.getsize(p): print(k,'no header'); continue
    F=[f for f in re.findall(r'(?m)^\+\+\+ b/(\S+)',open(p,errors='replace').read()) if os.path.exists(D+'/'+f)]
    N=D+'/new_'+k; shutil.copytree(I,N+'/rebuild/include'); r=subprocess.run(['patch','-p1','-s','-d',N,'-i',p],capture_output=True,text=True)
    if r.returncode: print(k,'PATCH FAILS',r.stdout[-200:]); continue
    S={os.path.basename(f) for f in F}; n=0
    while n!=len(S): n=len(S); S|={f for f,v in inc.items() if v&S}
    n=0
    while n!=len(S): n=len(S); S|={f for f,v in C.items() if v&S}
    A=sorted({m[1] for f in S for m in [re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$',f)] if m}); own={f[:8] for f in os.listdir(B+k+'/p')}
    open(D+'/rows_'+k,'w').write('\n'.join(A)+'\n')
    subprocess.run(['nice','-n','19','python3',W+'/'+os.environ['LT']+'/lane_merge/equiv_check.py',I,N+'/rebuild/include',D+'/eq_'+k,D+'/rows_'+k],cwd=W,capture_output=True)
    R=sorted({l.split('\t')[0] for l in open(D+'/eq_'+k) if l.strip()}-own); print(k,len(F),'headers',len(A),'includers,',len(R),'reached outside the kit:',' '.join(R[:60]),flush=True); shutil.rmtree(N)
shutil.rmtree(D)
