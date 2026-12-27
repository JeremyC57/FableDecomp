import os,subprocess,sys,glob,concurrent.futures as cf
sys.path.insert(0,os.environ['L']+'/v12/tr'); os.chdir(os.environ['L']+'/v12/tr'); import gen
L=os.environ['L'];S=os.environ['S'];D=L+'/v12/tr/'; H=glob.glob(L+'/v12/kt/head_*')[0]; TT=S+'/wt_cb4_t'; W=S+'/cb1tmp/trc/'; os.makedirs(W,exist_ok=True)
CC=H+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'
def one(a,src,K,N,M):
    n='%s_%d'%(a,M); o=W+n+'.obj'; c=W+n+'.cpp'
    open(c,'w').write('#pragma optimize("s", on)\n#define K %d\n#define N %d\n#define M %d\n'%(K,N,M)+open(D+'mut/'+src).read())
    if os.path.exists(o): os.remove(o)
    r=subprocess.run([sys.executable,'-I',CC,c,o,'-I'+H+'/rebuild/include'],capture_output=True,text=True,cwd=H,env=dict(os.environ,FABLE_ROOT=H,FABLE_REPO=H))
    if not os.path.exists(o): return a,M,'NO OBJECT '+r.stdout[:300]
    argn={0:1,1:2,2:0,3:1}[K]
    s=['llvm-objcopy','--redefine-sym','@FN@%d=%s'%(8+4*argn,gen.leaf(a))]
    if K==3: s+=['--redefine-sym','@BD@4=??1CParentDefClassBase@@UAE@XZ']
    r=subprocess.run(s+[o],capture_output=True,text=True)
    if r.returncode: return a,M,'OBJCOPY '+r.stderr[:200]
    w=W+n; os.makedirs(w,exist_ok=True); t=w+'/X_%s_test.cpp'%a; open(t,'w').write(open(D+'test/%s.cpp'%a).read())
    r=subprocess.run([sys.executable,L+'/t/onetest2.py',w+'/w',D+'tt2/rebuild/include',t],capture_output=True,text=True,cwd=TT,env=dict(os.environ,PASSTEXT=gen.PASS[a],ROWOBJ=o,FABLE_ROOT=TT,FABLE_REPO=TT))
    x=[l for l in r.stdout.split('\n') if l.strip() and not l.startswith('Z:') and '@Construct' not in l and '@Destroy' not in l]
    return a,M,' '.join(x[-2:])[:230]
J=[]
for t,(b,m,K,V) in gen.P.items():
    n=gen.size(b); J+=[(b,'m.cpp',0,n,M) for M in ((0,1,2,3,4,5,6,11) if b=='00451135' else (0,1))]
    if m: J+=[(t,'m.cpp',1,n,M) for M in ((0,1,2,3,4,5,6,7,8,9,10,11) if t=='00451957' else (0,1))]
for a in ('00486055','0059b32a'): J+=[(a,'m.cpp',2,0x18,M) for M in range(12)]
J+=[('00456cff','g.cpp',3,0,M) for M in range(10)]
import sys as _s
if len(_s.argv)>1: J=[(b,'m.cpp',0,gen.size(b),M) for b in ('00451135','00593351') for M in (0,12)]+[(t,'m.cpp',1,gen.size(gen.P[t][0]),M) for t in ('00451957','00593b3f') for M in (0,12)]
else: J=[j for j in J if j[0] in open(D+'all.lst').read().split()]
with cf.ThreadPoolExecutor(2) as x:
    R=list(x.map(lambda j: one(*j),J))
for a,M,t in R:
    p=t.rstrip().endswith('PASS')
    print('good' if p==(M==0) and ('FAIL' in t or p) and 'LINK' not in t else 'LOOK',a,M,t)
