# bytes.py ROW:LEAF... or ROW (leaf from a file's Leaf line): the leaf's own bytes of obj/ROW.new.obj, relocation fields masked, against Fable.exe at the row's catalog length; and at its own length
from lib import *
sys.path.insert(0,LT+'/coordinator'); from objeq_rename import coff
sys.path.insert(0,W+'/tools/decomp_pipeline'); import verify_and_land as V, reloc_identity as R
sys.path.insert(0,LT+'/pk_all'); import pk_all; LEN=pk_all.tables()[2]
def fn(obj,leaf):
    d=open(obj,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; sp,n=struct.unpack_from('<II',d,8); st=sp+18*n
    secs=[struct.unpack_from('<8sIIIIIIHHI',d,20+40*i) for i in range(ns)]; S=[]; i=0
    while i<n:
        r=d[sp+18*i:sp+18*i+18]; nm=d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0'*4 else r[:8].rstrip(b'\0')
        v,s,ty,cl,ax=struct.unpack_from('<IhHBB',r,8); S.append((nm.decode('latin1'),v,s,ty,cl)); i+=1+ax
    c=[x for x in S if x[0]==leaf and x[2]>0]
    if len(c)!=1: return None
    _,v,s,_,_=c[0]; se=secs[s-1]; end=min([x[1] for x in S if x[2]==s and x[1]>v and x[3]==0x20]+[se[3]])
    m=set()
    for k in range(se[7]):
        o,sy,t=struct.unpack_from('<IIH',d,se[5]+10*k)
        if v<=o<end: m|=set(range(o-v,o-v+4))
    return d[se[4]+v:se[4]+end],m
bad=0; ok=0
for x in sys.argv[1:]:
    a,_,leaf=x.partition(':'); o=L+'/obj/%s.new.obj'%a
    if not os.path.exists(o): print(a,'NO_OBJ'); bad+=1; continue
    r=fn(o,leaf) if leaf else None
    if r is None: print(a,'NO_LEAF',leaf); bad+=1; continue
    b,m=r; b=b.rstrip(b'\xcc') if False else b
    q=rd(int(a,16),len(b)); df=[i for i in range(len(b)) if i not in m and b[i]!=q[i]]
    cl=int(LEN.get(a) or 0)
    if df or cl!=len(b): bad+=1; print(a,'DIFF' if df else 'LEN','built',len(b),'catalog',cl,'first',df[:4],leaf[:80])
    else: ok+=1
print('equal',ok,'not',bad)
