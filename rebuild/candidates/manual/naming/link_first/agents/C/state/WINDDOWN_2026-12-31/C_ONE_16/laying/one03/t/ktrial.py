"""ktrial.py KIT LST [only=n|h]: compiles every row of LST from kt/head_* (h) and kt/KIT (n) with the catalog's flags (n: `=flags` lines of k/KIT.spec.tsv win) -> kt/obj/KIT/ROW.{h,n}.obj; prints failures and own-function result is own.py's job"""
import os,re,sys,glob,subprocess
L=os.environ['L']; K=sys.argv[1]; T=L+'/v12/one03/kt/'; H=sorted(glob.glob(T+'head_*'))[-1]; O=T+'obj/'+K; os.makedirs(O,exist_ok=True)
CC='/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'
ps=open(H+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''); F={}
sp=L+'/k/%s.spec.tsv'%K
if os.path.exists(sp):
    for l in open(sp):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and q[1]=='=flags': F[q[0]]=q[3]
C={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    m=re.search(r"Address = '(\w+)'",b)
    if m: C[m[1].lower()]={k:v for k,v in re.findall(r"(\w+) = '([^']*)'",b)}
fl=lambda s:[x for x in s.split() if x not in('/O2','/Oy','/W3')]
which=[x[5:] for x in sys.argv if x.startswith('only=')]; bad=0
for a in open(sys.argv[2]).read().split():
    if a not in C: print(a,'NOCAT'); continue
    for w,t in(('h',H),('n',T+K)):
        if which and w!=which[0]: continue
        o='%s/%s.%s.obj'%(O,a,w); s=t+'/rebuild/src/compiled/'+C[a]['Source']
        if not os.path.exists(s): print(a,w,'NOFILE',C[a]['Source']); continue
        if os.path.exists(o) and os.path.getmtime(o)>os.path.getmtime(s) and '-f' not in sys.argv: continue
        f=fl((F.get(a) if w=='n' else None) or C[a].get('CompilerFlags',''))
        r=subprocess.run(['timeout','170','python3','-I',t+CC,s,o,'-I'+t+'/rebuild/include']+f,capture_output=True,text=True,cwd=t,env=dict(os.environ,FABLE_ROOT=t,FABLE_REPO=t,PYTHONDONTWRITEBYTECODE='1'))
        if not os.path.exists(o): bad+=1; print(a,w,'FAIL',f,' '.join(re.findall(r'error.*',r.stdout+r.stderr)[:2])[:250],flush=True)
print('ktrial',K,'done, failed',bad)
