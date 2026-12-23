"""Virtual tables of classes that no PDB has, built from the PDB record of the base (RTTI gives the base) and from the landed names of the class's own slots.
A record's type field may be ('text', declaration, mangled name) instead of a type number."""
import subprocess
from names import *
def undname(l):
    o=subprocess.run(['llvm-undname']+list(l),capture_output=True,text=True).stdout.split('\n'); r={}
    for i,x in enumerate(o):
        if x in l and i+1<len(o): r[x]=o[i+1]
    return r
def text_of(sym,cls):
    u=undname([sym]).get(sym,''); m=re.match(r'(public|protected|private): virtual (.*?)\s*__thiscall (?:\w+::)*(\w+)(\(.*)$',u)
    if not m: return None
    t='%s %s%s'%(m.group(2),m.group(3),m.group(4)); t=re.sub(r'\b(class|struct|enum|union) ','',t).replace('(void)','()'); t=re.sub(r'\)(const)',r') \1',t)
    us=tuple((k,q) for k,q in re.findall(r'\b(class|struct|enum|union) ((?:\w+::)*\w+)(?!<)\b',m.group(2)+m.group(4)))
    if '<' in u: return None
    return {'public':3,'protected':2,'private':1}[m.group(1)],'virtual '+t,m.group(3),us
made={}
ADDR={}
def build(prim,retail,rowname):
    for sc,ts in prim.items():
        n=cxx(sc)
        if not n or any(n in VT[s] for s in VT) or len(ts)!=1: continue
        c=chain(ts[0]); b=next((cxx(x[0]) for x in c[2][1:] if x[1]==0 and x[0] and cxx(x[0]) in VT['Ego_r']),None)
        if not b or len(prim.get(scope(b),[]))!=1: continue
        r=retail(ts[0]); rb=retail(prim[scope(b)][0]); vb=VT['Ego_r'][b]
        if len(vb)!=len(rb) or len(r)<len(rb): continue
        out=[]
        for k,f in enumerate(r):
            if k<len(rb):
                x=vb[k]; own=x and x[1] if f==rb[k] else n; out.append(x and (x[0],own,x[2],x[3],f=='00bfea08',x[5],x[6]))
            else:
                y=text_of(rowname(f) or '',n)
                out.append((n,n,y[2],('text',y[1],rowname(f),y[3]),False,False,y[0]) if y and '@'+scope(n)+'@@' in rowname(f) else None)
        VT['Ego_r'][n]=out; BS['Ego_r'][n]=[(0,b)]; made[n]=ts[0]
LIB={'CTypedListBase':(0x12b1ab0,[('IsEqual','virtual int IsEqual(const void* a, const void* b) const','?IsEqual@CTypedListBase@@UBEHPBX0@Z'),('IsLess','virtual int IsLess(const void* a, const void* b) const','?IsLess@CTypedListBase@@UBEHPBX0@Z'),
  ('IsKeyEqual','virtual int IsKeyEqual(const void* key, const void* item) const','?IsKeyEqual@CTypedListBase@@UBEHPBX0@Z'),('IsKeyLess','virtual int IsKeyLess(const void* key, const void* item) const','?IsKeyLess@CTypedListBase@@UBEHPBX0@Z'),None])}
def lib(prim):
    for n,(a,l) in LIB.items():
        VT['Ego_r'][n]=[(n,n,x[0],('text',x[1],x[2],()),True,False,3) if x else (n,n,'__vecDelDtor',0,False,True,3) for x in l]; BS['Ego_r'][n]=[]; prim[scope(n)]=[a]; made[n]=a; ADDR[a]=n
