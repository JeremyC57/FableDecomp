"""hdcc.py LIST OUT : compiles head rows, two at a time, one while a landing runs"""
import sys,os; A=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; import subprocess,time
P={x[-12:-4]:x for x in open('w/J/cpps_now.txt').read().split()}; os.makedirs(A[1],exist_ok=True); CAT=C(); CC=W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'; run=[]; bad=0; t0=time.time()
def landing():
    l=open(S+'/landq.log').read().strip().splitlines()[-1]; return 'start' in l and 'landed' not in l
def reap(block):
    global bad,run
    while True:
        k=[]
        for a,p,f in run:
            if p.poll() is None: k.append((a,p,f)); continue
            f.seek(0); x=f.read(); f.close()
            if p.returncode: bad+=1; print(a,x[-250:].replace('\n',' | '),flush=True)
        done=len(k)<len(run); run=k
        if done or not block or not run: return
        time.sleep(.1)
import tempfile
L=[a for a in open(A[0]).read().split() if not os.path.exists(A[1]+'/%s.obj'%a)]
for i,a in enumerate(L):
    while len(run)>=(1 if landing() or 'one' in A else 2): reap(True)
    c=CAT[a]; f=tempfile.TemporaryFile('w+',encoding='utf-8',errors='replace'); env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],C32X_TOOLSET=c.get('Compiler') or '')
    run.append((a,subprocess.Popen(['nice','-n','12','python3','-I','-B',CC,W+P[a],os.path.abspath(A[1]+'/%s.obj'%a)]+(c.get('CompilerFlags') or '').split(),env=env,stdout=f,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL),f))
    if i%200==199: print(i+1,int(time.time()-t0),'s',flush=True)
while run: reap(True)
print('DONE',len(L),'bad',bad,int(time.time()-t0),'s')
