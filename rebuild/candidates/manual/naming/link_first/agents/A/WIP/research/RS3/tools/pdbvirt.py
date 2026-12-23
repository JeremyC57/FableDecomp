"""Virtual functions of every class of the three PDBs, slot by slot. VT[set][class 'A::B'] = [(introducing class, class that owns the body, name, type index, pure, compiler-made)],
PUB[set][(scope 'B@A', name)] = {mangled names}; BASE[set][class] = [(offset, base)]."""
from common import *
import pdbdata
P=S+'/pdb/debug tlc/'
_p=ME+'pdbvirt.pkl'
def fields(p,i):
    out=[]
    while i:
        k,b=p.t[i]; o,i=0,0
        if k!=0x1203: break
        while o<len(b):
            if b[o]>=0xF0: o+=b[o]&15; continue
            k=struct.unpack_from('<H',b,o)[0]
            if k==0x1400:
                a=struct.unpack_from('<H',b,o+2)[0]; t=struct.unpack_from('<I',b,o+4)[0]; v,q=p._num(b,o+8); out.append(('base',v,t)); o=q
            elif k==0x150D: _,q=p._num(b,o+8); o=b.index(b'\0',q)+1
            elif k in(0x1401,0x1402): o=p._num(b,p._num(b,o+12)[1])[1]; out.append(('vbase',0,0))
            elif k==0x1409: o+=8; out.append(('vfptr',0,0))
            elif k==0x1404: i,o=struct.unpack_from('<I',b,o+4)[0],len(b)
            elif k==0x150F:
                n,ml=struct.unpack_from('<HI',b,o+2); e=b.index(b'\0',o+8); nm=b[o+8:e].decode('latin-1'); o=e+1
                m=p.t[ml][1]; q=0
                while q<len(m):
                    a,_,ty=struct.unpack_from('<HHI',m,q); q+=8; vo=None
                    if a>>2&7 in(4,6): vo=struct.unpack_from('<I',m,q)[0]; q+=4
                    out.append(('m',nm,ty,a,vo))
            elif k==0x1511:
                a,ty=struct.unpack_from('<HI',b,o+2); q=o+8; vo=None
                if a>>2&7 in(4,6): vo=struct.unpack_from('<I',b,q)[0]; q+=4
                e=b.index(b'\0',q); out.append(('m',b[q:e].decode('latin-1'),ty,a,vo)); o=e+1
            elif k in(0x150E,0x1510): o=b.index(b'\0',o+8)+1
            elif k==0x1502: o=b.index(b'\0',p._num(b,o+4)[1])+1
            else: raise ValueError(hex(k))
    return out
def sig(p,ty):
    """(argument type list index, const this) of a member function type"""
    k,b=p.t[ty]
    if k!=0x1009: return (ty,)
    ret,cls,this,cc,at,np,al,adj=struct.unpack('<IIIBBHIi',b[:24+0])  if len(b)>=24 else (0,)*8
    return (al,this and p.t[p.t[this][1] and struct.unpack_from('<I',p.t[this][1],0)[0]][0]==0x1001 if this>=0x1000 else 0,ret)
def build(path):
    p=pdbdata.Pdb(path); F={}
    for nm,i in p.full.items():
        fl=struct.unpack_from('<I',p.t[i][1],4)[0]
        try: F[nm]=fields(p,fl)
        except Exception as e: F[nm]=[]
    vt={};bases={}
    nmof=lambda t:p._class(t)[1]
    for c,f in F.items(): bases[c]=[(x[1],nmof(x[2])) for x in f if x[0]=='base']
    def args(ty):
        try: s=sig(p,ty); return s[:2]
        except Exception: return None
    def comp(c,dep=0):
        if c in vt: return vt[c]
        if dep>40 or c not in F: return []
        v=[]
        for off,b in bases[c]:
            bv=comp(b,dep+1)
            if bv and off==0: v=list(bv);break
        own=[]
        for x in F[c]:
            if x[0]!='m': continue
            _,nm,ty,a,vo=x; pr=a>>2&7
            if pr not in(1,4,5,6): continue
            it=(nm,ty,pr in(5,6),bool(a&0x100),a&3)
            if vo is not None: own.append((vo//4,it))
            else:
                for k,s in enumerate(v):
                    if s and ((s[2][0]=='~' and nm[0]=='~') or (s[2]==nm and args(s[3])==args(ty))):
                        v[k]=(s[0],c,nm,ty,it[2],it[3],it[4]); break
        for k,it in own:
            while len(v)<=k: v.append(None)
            v[k]=(c,c)+it
        vt[c]=v; return v
    for c in F: comp(c)
    pub=C.defaultdict(set)
    for n in p.vars:
        m=re.match(r'\?\?_[GE]((?:[^@]+@)+)@',n)
        if m: pub[(m.group(1)[:-1],'~')].add(n); continue
        m=re.match(r'\?(\w+)@((?:[^@]+@)+)@[A-Z]',n) or re.match(r'\?()\?1((?:[^@]+@)+)@[A-Z]',n)
        if m: pub[(m.group(2)[:-1],m.group(1) or '~~')].add(n)
    return {c:v for c,v in vt.items() if v},dict(pub),bases,{x:p.classes.get(x) for x in vt}
if __name__=='__main__':
    D={}
    for s in ('Ego_r','FableWin','Ego_d'): D[s]=build(P+s+'.pdb'); print(s,len(D[s][0]),len(D[s][1]),flush=True)
    pickle.dump(D,open(_p,'wb'))
else: D=pickle.load(open(_p,'rb')) if os.path.exists(_p) else {}
