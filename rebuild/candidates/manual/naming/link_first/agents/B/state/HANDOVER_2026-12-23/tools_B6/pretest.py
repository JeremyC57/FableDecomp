"""pretest.py KDIR [ADDR...] : (env3) behaviour tests of the trial sources KDIR/src, KDIR/thin and tests KDIR/tests against wt3 (HEAD), through kit_tests.py with a throw-away kit folder; finds tests that declare a respelt name before a build"""
import sys,os,glob,shutil,subprocess
B='LANEROOT/p9_b6'; W=os.environ['W']; K=os.path.abspath(sys.argv[1]); F=B+'/w2/fk'; KN='PRE_'+os.path.basename(K); D=F+'/codex_review/kits/'+KN
shutil.rmtree(D,ignore_errors=True); os.makedirs(D+'/stage/rebuild'); rows=[]
for f in sorted(glob.glob(K+'/src/*.cpp')+glob.glob(K+'/thin/*.cpp')):
    a=os.path.basename(f)[:-4]; rows.append(a); p=glob.glob(f'{W}/rebuild/src/compiled/00/*/*_{a}.cpp')+glob.glob(f'{W}/rebuild/src/compiled/01/*/*_{a}.cpp'); assert len(p)==1,(a,p)
    q=D+'/stage/'+os.path.relpath(p[0],W); os.makedirs(os.path.dirname(q),exist_ok=True); shutil.copyfile(f,q)
import re
if glob.glob(K+'/hdr/*.patch'):   # the kit's header edits, on copies in the stage
    P=[(f,re.findall(r'^\+\+\+ b/(\S+)',open(f).read(),re.M)) for f in sorted(glob.glob(K+'/hdr/*.patch'))]
    for f,L in P:
        for x in L:
            q=D+'/stage/'+x; os.makedirs(os.path.dirname(q),exist_ok=True)
            if not os.path.exists(q) and os.path.exists(W+'/'+x): shutil.copyfile(W+'/'+x,q)
        subprocess.run(['patch','-p1','-s','-F0','-N','--no-backup-if-mismatch','-i',f],cwd=D+'/stage')
for f in glob.glob(K+'/tests/*_test.cpp'):
    a=os.path.basename(f)[:8]; p=glob.glob(f'{W}/rebuild/tests/0?/*/*_{a}_test.cpp'); assert len(p)==1,(a,p)
    q=D+'/stage/'+os.path.relpath(p[0],W); os.makedirs(os.path.dirname(q),exist_ok=True); shutil.copyfile(f,q)
open(D+'/rows.txt','w').write('\n'.join(sys.argv[2:] or rows)+'\n')
subprocess.run(['python3',os.environ['LT']+'/link_first/coordinator/kit_tests.py',KN],cwd=W,env=dict(os.environ,S=F))
