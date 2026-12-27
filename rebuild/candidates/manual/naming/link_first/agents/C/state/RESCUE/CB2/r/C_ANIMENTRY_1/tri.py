# tri.py SW1,SW2.. [ROW..] : every row of the kit that includes engine/CAnimationEntry.h, with these switches in front: own function against HEAD's object, the two copies against the homes
import os,sys,re,subprocess
from concurrent.futures import ThreadPoolExecutor
S=os.environ['S'];L=os.environ['L'];A=L+'/r/C_ANIMENTRY_1/'; sw=sys.argv[1]; sys.path.insert(0,L+'/r/C_TESTS_3'); import tl
W=tl.W; C=W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
DT='??1CAnimationEntry@@QAE@XZ'; AS='??4CAnimationEntry@@QAEAAV0@ABV0@@Z'
drop=[x[1:] for x in sw.split(',') if x.startswith('-')]; add=[x for x in sw.split(',') if x and x[0]!='-']; tag=os.environ.get('TAG','t')
def cc(c,o,a):
    if os.path.exists(o): os.unlink(o)
    r=subprocess.run(['timeout','100','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',c,o]+tl.flags(a)+['-I'+A+'inc','-I'+W+'/rebuild/include'],capture_output=True,text=True)
    m=re.search(r'error C\d+: .*',r.stdout+r.stderr); return m[0][:150] if m else ''
def leafs(o): return subprocess.run(['python3',L+'/tools/objsym.py',o,'.'],capture_output=True,text=True,stdin=subprocess.DEVNULL).stdout
def cmp(s,x,y): r=subprocess.run(['python3','-I',C,s,x,y],capture_output=True,text=True).stdout.strip().split('\n'); q=[z.split('\t') for z in r]; z=[k for k in q if k[0]=='size']; return (r[-1] if r!=[''] else 'NONE')+(' %s'%z[0][2] if z and r[-1]!='IDENTICAL' else '')
SELF=dict(l.split('\t')[:2] for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='latin-1') if '\t' in l)
def src(a):
    p=[f for f in tl.FL if f.endswith('_%s.cpp'%a)][0]; t=tl.head(p)
    for _ in range(3):
        m=re.search(r'#include "\.\./src/compiled/(\S+)"\n?',t)
        if not m: break
        t=t.replace(m[0],tl.head('rebuild/src/compiled/'+m[1]))
    return t
def one(a):
    t=src(a)
    if 'engine/CAnimationEntry.h' not in t: return a,'no header'
    h=A+'v/%s_h.cpp'%a; ho=h[:-4]+'.obj'
    if not os.path.exists(ho): open(h,'w',encoding='latin-1').write(t); cc(h,ho,a)
    u=t
    for d in drop: u=u.replace('#define FABLE_RETAIL_%s\n'%d,'')
    i=u.index('\n#')+1; u=u[:i]+''.join('#define FABLE_RETAIL_%s\n'%x for x in add if '#define FABLE_RETAIL_%s\n'%x not in u)+u[i:]
    c=A+'v/%s_%s.cpp'%(a,tag); o=c[:-4]+'.obj'; open(c,'w',encoding='latin-1').write(u); e=cc(c,o,a)
    if e or not os.path.exists(o): return a,'COMPILE '+e
    n=SELF.get(a) or (re.search(r'(?m)^// Leaf: (\S+)',t) or [0,''])[1]
    return a,'own %s | dtor %s | assign %s'%(cmp(n,ho,o),cmp(DT,A+'e/00450bba.obj',o),cmp(AS,A+'e/00471a09.obj',o))
R=sys.argv[2:] or open(A+'in_all.txt').read().split()
if __name__=='__main__':
    with ThreadPoolExecutor(2) as P:
        for a,z in P.map(one,R): print(a,z,flush=True)
