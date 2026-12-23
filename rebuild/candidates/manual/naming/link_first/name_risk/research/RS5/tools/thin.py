"""thin.py: split variables: the unit owner per variable and ready thin rows (Option S) for the rows whose function the owner's object already holds"""
import sys; sys.argv=sys.argv[:1]
import ccrow,copies
from ccrow import *
import re,pickle,proof
from varusers import V,U
from varunits import R,incl,statics
def ob(a):
    p=ME+'/work/cc/unit/%s.obj'%a
    return L.Obj(open(p,'rb').read()) if os.path.exists(p) else None
def var(sym): return re.sub(r'\?A0x\w+','?A0x',sym.rsplit('@',1)[0])
def which(o,a,v):
    """_$En of o that is retail's function at a and refers to the variable at v, by name"""
    copies._o['u']=o; names={var(x) for x in v[2].split()}; r=[]
    for n in statics(o):
        x=copies.cmp('u',n,int(a,16))[0]
        if x!='equal' and not x.startswith('callee'): continue
        rel=[re.sub(r'\?A0x\w+','?A0x',m) for _,m,_ in copies.relocs(o,n)]
        ok=any(m.split('@')[0]==y.split('@')[0] for m in rel for y in names)
        if ok: r.append((n,x))
    return r
def holds(o,b):
    copies._o['u']=o; return copies.cmp('u',selfn[b],int(b,16))[0]
OUT={}     # variable -> (owner, {row: (En or self, proof)}, rest)
def unit(v):
    al=[a for a in re.split('[ ,]+',v[3]) if a in src]; real=[a for a in al if a<'01210000' ]; ini=[a for a in al if a>='01210000']
    return al,real,ini
if __name__=='__main__':
    for v in V:
        al,real,ini=unit(v); best=None
        for c in real or ini:
            if incl(c): continue
            o=ob(c)
            if not o: continue
            got={}
            for b in al:
                if b==c: continue
                if b>='01210000': w=which(o,b,v); got[b]=w[0] if w else None
                else: h=holds(o,b); got[b]=(selfn[b],h) if h in('equal',) or h.startswith('callee') else None
            n=sum(x is not None for x in got.values())
            if best is None or n>best[1]: best=(c,n,got)
        OUT[v[0]]=best
        print(v[0],v[2].split('@')[0],'owner',best[0] if best else None,best[1] if best else '','of',len(al)-1,{b:(x[0][-14:],x[1][:30]) if x else None for b,x in (best[2] if best else {}).items()} if len(al)<6 else '')
    pickle.dump(OUT,open(ME+'/work/thin.pkl','wb'))
