"""selchg.py KDIR : (run with env3) rows of KDIR/src whose HEAD object defines a symbol strongly and whose trial object (w2/try/ADDR) shows it pick-any: the landed definers outside the kit (sr/loc/defs.tsv),
the case gate step 6b stops on when one of them is strong, or differs and is used"""
import sys,os,glob,subprocess
K=sys.argv[1]; W=os.environ['W']; B='/opt/fable_lane/p9_b6'; A=[os.path.basename(f)[:-4] for f in glob.glob(K+'/src/*.cpp')]
sy=lambda o:{l.split()[1]:l.split()[0] for l in subprocess.run(['python3',B+'/tools/syms.py',o],capture_output=True,text=True).stdout.splitlines()}
D={}
for l in open('/opt/fable_lane/sr/loc/defs.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t'); D[q[0]]=q[1].split()
os.makedirs(B+'/w2/headobj',exist_ok=True)
for a in sorted(A):
    n='%s/w2/try/%s/%s.obj'%(B,a,a)
    if not os.path.exists(n): print(a,'NO TRIAL OBJECT'); continue
    p=glob.glob('%s/rebuild/src/compiled/00/*/*_%s.cpp'%(W,a))[0]; w=B+'/w2/headobj/'+a; h=w+'/%s.obj'%a
    if not os.path.exists(h):
        t=open(p,encoding='utf-8',errors='replace').read().replace('\r',''); import re
        m=re.search(r'^//\s*Flags:\s*(.*)$',t,re.M); os.makedirs(w,exist_ok=True)
        subprocess.run(['nice','-n','10','python3','-I','-B','tools/decomp_pipeline/linux_lane/lane_tools/pk_all/one.py',p,a,w]+(m.group(1).split() if m else []),capture_output=True,cwd=W)
    if not os.path.exists(h): print(a,'NO HEAD OBJECT'); continue
    N,H=sy(n),sy(h)
    for s,k in sorted(N.items()):
        if k=='P' and H.get(s) not in (None,'P'):
            o=[x for x in D.get(s,[]) if x not in A]; print(a,'%s->P'%H[s],len(o),s[:130],' '.join(o[:12]))
