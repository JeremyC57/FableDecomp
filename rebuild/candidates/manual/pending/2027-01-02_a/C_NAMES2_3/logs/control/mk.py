"""mk.py [ROW...] : the texts, the headers and the tests , K = kit folder with src.py (LEAF PAR FLAGS HED SAME texts) and tests.py, into st/ (from a clean worktree), compiled and tested"""
import os,re,sys,subprocess; only=sys.argv[1:]; sys.argv=['x','x','x']; W=os.environ['W'].rstrip('/')+'/'; K=os.environ['K'].rstrip('/')+'/'; sys.path[:0]=[K[:-1],os.environ['KEEP'],os.environ['S']+'/oc/pyemu']
import copies7 as Z7; from lib7 import funcs; from src import *; from tests import tests
if not os.environ.get('TRIAL') and subprocess.run(['git','status','--porcelain','rebuild'],cwd=W,capture_output=True,text=True).stdout: sys.exit('the worktree is not clean')
CAT=open(W+'rebuild/build_candidates.ps1',errors='replace').read()
def info(a): i=CAT.index("Address = '%s'"%a); e=CAT[i:CAT.index('\n    }',i)]; return [re.search(r"\b%s = '([^']*)'"%k,e)[1] for k in('Source','TestSource','PassPattern')]
def put(f,x): f=K+'st/rebuild/'+f; os.makedirs(os.path.dirname(f),exist_ok=True); open(f,'w').write(x)
def cc(f,o,fl=()):
    os.path.exists(o) and os.remove(o); r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o,*fl],cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],FABLE_HDR_OVERLAY=K+'st/rebuild/include'),capture_output=True,text=True)
    return '' if os.path.exists(o) else (r.stdout+r.stderr)[-700:]
if __name__=='__main__':
    H={}
    for f,a,b in HED: H[f]=H.get(f) or open(W+'rebuild/'+f,newline='').read(); assert H[f].count(a)==1,(f,a[:60]); H[f]=H[f].replace(a,b)
    for f,x in H.items(): put(f,x)
    for f,x in globals().get('NEW',{}).items(): put(f,x)   # new headers (main commits them before the kit)
    T=texts(lambda a:info(a)[0]); X=tests(); os.makedirs(K+'o',exist_ok=True); assert set(X)<=set(LEAF) and set(T)|set(SAME)==set(LEAF),(set(X)^set(LEAF),set(T)^set(LEAF)); [print('no test yet',a) for a in LEAF if a not in X]
    for a in LEAF:
        S,TS,P=info(a)
        if a in X: put('tests/'+TS,X[a]); assert P in X[a],a
        if a in T: put('src/compiled/'+S,T[a])
    for a in LEAF:
        if only and a not in only: continue
        p=PAR.get(a,a); S=info(p)[0]; f=K+'st/rebuild/src/compiled/'+S; f=f if os.path.exists(f) else W+'rebuild/src/compiled/'+S; o=K+'o/%s.obj'%p; e=cc(f,o,FLAGS.get(a,()))
        if e: print(a,'NO OBJECT',e); continue
        F=funcs(o); v=F.get(LEAF[a])
        if a not in X: print(a,'missing' if not v else Z7.eq(v[1],v[2],int(a,16)) or 'EQ','pick-any' if v and v[0]==2 else 'strong','| no test'); continue
        q=subprocess.run(['python3',os.environ['KEEP']+'/runtest.py',o,K+'st/rebuild/tests/'+info(a)[1],info(a)[2],K+'w_'+a],capture_output=True,text=True)
        print(a,'missing' if not v else Z7.eq(v[1],v[2],int(a,16)) or 'EQ','pick-any' if v and v[0]==2 else 'strong','|',(q.stdout+q.stderr)[:900].strip(),flush=True)
