"""ev.py : ev(text, tag) compiles a unit text and compares every row function and every reached helper with Fable.exe"""
import sys,os,re,subprocess,glob; _a=sys.argv; sys.argv=['x','x','x']; import copies7 as Z7; from lib7 import *; sys.argv=_a
KD=os.environ['L']+'/kit_C_TRADE_1/'; ROWS=re.findall(r'^// (00[0-9a-f]{6})$',open(KD+'base.cpp',encoding='latin1').read(),re.M)
LEAF={}
for a in ROWS:
    f=glob.glob(W+'rebuild/src/compiled/00/5*/*_%s.cpp'%a)[0]; LEAF[a]=re.search(r'//\s*Leaf:\s*(\S+)',open(f,encoding='latin1').read())[1] if a!='005ae972' else '?OpenActualBuyInventoryPC@CTCInventoryTrade@@QAEXXZ'
def comp(text,tag):
    o=KD+'min/'+tag; open(o+'.cpp','w',encoding='latin1').write(text)
    if os.path.exists(o+'.obj'): os.remove(o+'.obj')
    env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1])
    c=subprocess.run(['timeout','-k','2','12','nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',o+'.cpp',o+'.obj'],cwd=W,capture_output=True,text=True,env=env)
    return (o+'.obj' if os.path.exists(o+'.obj') else None),c.stdout+c.stderr
def ev(text,tag='t'):
    """list of faults, empty = all right"""
    ob,msg=comp(text,tag)
    if not ob: return ['COMPILE '+' | '.join(l[-150:] for l in msg.split('\n') if 'error' in l)[:400]]
    F=funcs(ob); bad=[]; reach=[]
    for a in ROWS:
        n=LEAF[a]
        if n not in F: bad.append('MISSING '+a); continue
        reach.append(n); w=Z7.eq(F[n][1],F[n][2],int(a,16))
        if w: bad.append('NEQ '+a)
    for n,(s,b,r) in F.items():
        if s!=2 and n not in LEAF.values(): bad.append('STRONG '+n[:60])
    i=0
    while i<len(reach):
        for _,t,m in F[reach[i]][2]:
            if m in F and m not in reach: reach.append(m)
        i+=1
    for n in reach:
        if n in LEAF.values(): continue
        Q=Z7.B.get(n,set()); s,b,r=F[n]
        if not Q: bad.append('NOADDR '+n[:70]); continue
        if min(bool(Z7.eq(b,r,int(q,16))) for q in Q): bad.append('COPY %s %s'%(sorted(Q)[0],n[:60]))
    return bad
