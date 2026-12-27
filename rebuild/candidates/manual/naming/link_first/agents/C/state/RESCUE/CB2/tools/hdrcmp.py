"""hdrcmp.py KIT ROWFILE : every row source of ROWFILE (git paths) compiled with HEAD's headers and with r/KIT/inc first; lists functions whose bytes differ and names that came or went. e.sh first."""
import os,sys,re,struct,subprocess,shutil
from concurrent.futures import ThreadPoolExecutor
S=os.environ['S']; W=S+'/wt_cb2_h'; os.chdir(W); K,f=sys.argv[1:3]; R=S+'/lanes/CB2/r/'+K; O=R+'/hc'; os.makedirs(O,exist_ok=True)
# N = a whole copy of the include tree with r/KIT/inc laid over it: with a mere -I in front a header of rebuild/include finds HEAD's neighbour first (0067f220, 2026-12-27)
N=S+'/cb2tmp/incfull_'+K; subprocess.run(['rm','-rf',N]); shutil.copytree(W+'/rebuild/include',N); shutil.copytree(R+'/inc',N,dirs_exist_ok=True)
ps=open('rebuild/build_candidates.ps1',encoding='latin-1').read()
def flags(a):
    i=ps.index("Address = '%s'"%a); m=re.search(r"CompilerFlags = '([^']*)'",ps[i:ps.index('\n    }',i)]); return [x for x in (m[1].split() if m else []) if x not in ('/O2','/Oy','/W3')]
def obj(p):
    d=open(p,'rb').read(); n,_,sp,ns=struct.unpack('<HIII',d[2:16]); st=sp+18*ns; sy=[]; i=0
    def nm(b): return d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0].decode() if b[:4]==b'\0\0\0\0' else b.rstrip(b'\0').decode('latin-1')
    while i<ns:
        e=d[sp+18*i:sp+18*i+18]; v,sc,ty,cl,ax=struct.unpack('<IhHBB',e[8:]); sy.append((nm(e[:8]),v,sc,cl)); sy+=[None]*ax; i+=1+ax
    F={}
    for s in sy:
        if s and s[2]>0 and s[3]==2:
            h=d[20+40*(s[2]-1):20+40*s[2]]; sz,rp,rl,_,nr=struct.unpack('<IIIIH',h[16:34]); r=[]
            for j in range(nr):
                o,k,t=struct.unpack('<IIH',d[rl+10*j:rl+10*j+10]); r.append((o,re.sub(r'^\$S?[A-Z]*\d+$','$',sy[k][0]),t))
            b=d[rp:rp+sz] if rp else b'\0'*sz; F[s[0]]=(b[s[1]:],r)
    return F,{s[0] for s in sy if s and s[3]==2}
def one(src):
    a=src[-12:-4]; out=[]
    for w,inc in (('h',['-I'+W+'/rebuild/include']),('n',['-I'+N])):
        o='%s/%s.%s.obj'%(O,a,w)
        if os.path.exists(o): os.unlink(o)
        e=dict(os.environ); e.pop('FABLE_HDR_OVERLAY',None)
        cpp=R+'/e/'+a+'.cpp' if w=='n' and os.path.exists(R+'/e/'+a+'.cpp') else src
        r=subprocess.run(['timeout','110','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',cpp,o]+flags(a)+inc,capture_output=True,text=True,env=e)
        if not os.path.exists(o): return a,['NO OBJECT '+w+' '+(r.stdout+r.stderr)[-300:]]
    (F0,N0),(F1,N1)=obj('%s/%s.h.obj'%(O,a)),obj('%s/%s.n.obj'%(O,a))
    m={x:y for x in N0-N1 for y in N1-N0 if y==re.sub(r'@@[IQA]AE',lambda z:'@@QAE',x)}
    for x in sorted(N0-N1-set(m)): out.append('GONE '+x)
    for y in sorted(N1-N0-set(m.values())): out.append('CAME '+y)
    for x,y in sorted(m.items()): out.append('NAME '+x)
    for x,(b,r) in F0.items():
        y=m.get(x,x)
        if y in F1 and (b!=F1[y][0] or [(o,m.get(k,k),t) for o,k,t in r]!=F1[y][1]): out.append('BODY '+x)
    return a,out
L=[l.strip() for l in open(f) if l.strip()]; tot={}
with ThreadPoolExecutor(2) as X:
    for a,o in X.map(one,L):
        print(a,'same' if not o else ''); [print('   ',x[:260]) for x in o]
        for x in o: tot[x[:5]]=tot.get(x[:5],0)+1
print('ROWS',len(L),tot)
