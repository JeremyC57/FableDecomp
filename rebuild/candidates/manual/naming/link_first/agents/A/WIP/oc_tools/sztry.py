"""sztry.py LIST OUT : rows compiled again with optimize("s") from the first line on; own function equal to the present object's?, copies that change"""
import sys,os,subprocess,struct,collections
from concurrent.futures import ThreadPoolExecutor
S=os.environ['S']; ROOT=os.environ['FABLE_ROOT']; LP=S+'/lanes/LK2/lp5'; sys.path[:0]=[ROOT+'/tools/decomp_pipeline',ROOT+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator']
A=open(sys.argv[1]).read().split(); OUT=sys.argv[2]; a_=sys.argv; sys.argv=['x']; os.environ['LANDVERIFY_WORK']=S+'/oc/szw'; import verify_and_land as V, inretail as R; os.chdir(ROOT)
sys.path.insert(0,S+'/oc'); import al16 as L
rows={q[0]:q for q in (l.rstrip('\n').split('\t') for l in open(LP+'/rows.tsv'))}
import glob; W=S+'/oc/szw/o'; os.makedirs(W,exist_ok=True); g=collections.defaultdict(list)
for a in A: g[(rows[a][2],rows[a][3])].append(a)
envs={}
for t in {k[0] for k in g}: V.use_toolset(t); envs[t]=(str(V.CL_EXE),V.toolset_env(V.env()))
V.use_toolset('')
def run(j):
    (t,fl),c=j; d='%s/%s'%(W,c[0]); os.makedirs(d,exist_ok=True)
    for a in c:
        s=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]; open('%s/%s.cpp'%(d,a),'w',encoding='utf-8').write('#pragma optimize("s", on)\n'+V.vc71(open(s,encoding='utf-8').read()))
    r='%s/cl.rsp'%d; open(r,'w').write('\n'.join(['/nologo','/c']+fl.split()+['/Fo'+V.wpath(d)+'\\','/Fd'+V.wpath(d)+'\\']+['"%s"'%V.wpath('%s/%s.cpp'%(d,a)) for a in c])+'\n'); exe,e=envs[t]
    subprocess.run([V.WINE,exe,'@'+V.wpath(r)],capture_output=True,env=e,timeout=1500,cwd=d)
    return d,c
def norm(x):
    code,rel=x; m={k for o,_,_ in rel for k in range(o,o+4)}; return bytes(0 if i in m else b for i,b in enumerate(code)),tuple((o,t) for o,_,t in rel)
jobs=[(k,v[i:i+40]) for k,v in sorted(g.items()) for i in range(0,len(v),40)]; n=collections.Counter(); out=open(OUT,'w')
with ThreadPoolExecutor(3) as ex:
    for d,c in ex.map(run,jobs):
        for a in c:
            p='%s/%s.obj'%(d,a); leaf=L.LEAF.get(a)
            if not os.path.exists(p): r=('no object','')
            else:
                new={f:norm((x,y)) for f,x,y in R.functions(p,'')}; old={f:norm((x,y)) for f,x,y in R.functions(LP+'/obj/%s.obj'%a,'')}
                r=('own function equal' if leaf in new and new[leaf]==old.get(leaf) else 'own function changes', '%d other functions, %d change'%(len(old)-1,sum(new.get(f)!=old[f] for f in old if f!=leaf)))
            n[r[0]]+=1; out.write('%s\t%s\t%s\t%s\n'%(a,r[0],r[1],leaf))
print(n)
