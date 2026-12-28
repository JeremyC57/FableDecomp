"""sw.py: variants of 00ac8c80; reports length and the number of differing normalised lines for own function and MakeOrthogonal"""
import os,sys,subprocess,difflib,re,itertools
from concurrent.futures import ThreadPoolExecutor
L=os.environ['L'];S=os.environ['S'];V=S+'/cb1tmp/vc/'; sys.path.insert(0,L+'/t')
import glob
H=glob.glob(L+'/v12/kt/head_*')[0]; D=L+'/v12/q2/'
OWN='?ComputeVertexCost@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCOptimisedVertex@2@@Z'
MO='?MakeOrthogonal@COptimisedPrimitive@QuadricOptimiserInternals@@ABE?AVC3DVector@@ABV3@0@Z'
def norm(l):
    l=re.sub(r'\s+',' ',l).strip(); l=re.sub(r'^(j\w+|call) .*',r'\1',l); l=re.sub(r' (\?|__real|_).*$','',l); return re.sub(r'\[(eax\*4 \+ )?0x(1[0-9a-f]{6})\]',lambda m:'[%s]'%('eax*4' if m[1] else '0'),l)
def ref(a,n):
    return [norm(l.split(' ',1)[1]) for l in subprocess.run(['python3',L+'/t/xdis.py',a,str(n)],capture_output=True,text=True).stdout.splitlines() if ' ' in l]
R=ref('00ac8c80',1597); RM=ref('00ac7200',255)
def run(name,src,fl='/Gr'):
    f=V+'v_%s.cpp'%name; o=V+'v_%s.obj'%name; open(f,'w').write(src)
    if os.path.exists(o): os.remove(o)
    e=dict(os.environ,FABLE_ROOT=H,FABLE_REPO=H)
    p=subprocess.run(['nice','-n','15','python3','-I',H+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o,'-I'+V+'inc','-I'+D+'inc','-I'+H+'/rebuild/include']+fl.split(),capture_output=True,text=True,env=e,cwd=H)
    if not os.path.exists(o): return name,9999,0,p.stdout[-300:]
    r=[]
    for n,x in((OWN,R),(MO,RM)):
        t=subprocess.run(['python3',L+'/t/odis.py',o,n],capture_output=True,text=True).stdout.splitlines(); y=[norm(l[5:]) for l in t]
        while y and x and y[-1] in('nop','int3'): y.pop()
        r.append(sum(1 for d in difflib.unified_diff(x,y,lineterm='',n=0) if d[0] in '+-' and d[:3] not in('+++','---')))
    os.remove(o); return name,r[0],r[1],''
def sweep(vs):
    with ThreadPoolExecutor(3) as ex: res=list(ex.map(lambda v:run(*v),vs))
    for r in sorted(res,key=lambda r:r[1]): print(*r)
