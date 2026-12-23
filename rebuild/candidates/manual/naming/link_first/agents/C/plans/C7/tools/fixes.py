"""fixes.py: extra edit forms on top of respell.edit
 r1(t,X,P): the row's own (real) class calls its base destructor under a method name (`this->Dtor()`): qualified call of the shared CResource destructor
 vfix(t,C): candidates after class C got its proven virtual destructor: explicit calls qualified, the vptr word taken out of the first data member or the pads"""
import re
def blank(t): return re.sub(r'//[^\n]*|/\*.*?\*/|"[^"\n]*"',lambda m:' '*len(m[0]),t,flags=re.S)
def r1(t,X,P):
    m=re.match(r'\?(\w+)@(\w+)@@[QAUEI]+XXZ$',X); q=re.match(r'\?\?1(\w+)@@U?[QU]AE@XZ$',P)
    if not m or not q or q[1]!='CResource': return None
    meth,cls=m[1],m[2]; b=blank(t)
    calls=list(re.finditer(r'\b(\w+)\s*(->|\.)\s*%s\s*\(\s*\)'%meth,b)); 
    if len(calls)!=1 or '#include "engine/CResource.h"' in t: return None
    c=calls[0]; obj=c[1] if c[2]=='->' else '&'+c[1]
    t=t[:c.start()]+'((CResource*)%s)->CResource::~CResource()'%obj+t[c.end():]
    d=re.search(r'[ \t]*void\s+%s\s*\(\s*\)\s*;[ \t]*(//[^\n]*)?\n?'%meth,t)
    if not d or t.count(meth+'(')!=1: return None
    s=d[0]; t=t[:d.start()]+(' ' if not s.endswith('\n') else '')+t[d.end():]
    i=0
    for h in re.finditer(r'^//[^\n]*\n|^\s*\n',t,re.M):
        if h.start()==i: i=h.end()
        else: break
    k=re.compile(r'^class CResource\s*;[^\n]*\n',re.M); t=k.sub('',t)
    return t[:i]+'#define FABLE_RETAIL_DEF_CLASS_BASE\n#include "engine/CResource.h"\n'+t[i:]
def vfix(t,C):
    out=[]
    q=re.sub(r'(->|\.)\s*~%s\s*\(\s*\)'%C,lambda m:'%s%s::~%s()'%(m[1],C,C),t)
    if q!=t: out.append(q)
    for z in [q]:
        b=blank(z); m=re.search(r'\b(class|struct)\s+%s\b[^;{]*\{'%C,b)
        if not m: continue
        e=b.index('}',m.end()); body=z[m.end():e]
        a=re.search(r'\b((?:unsigned |signed )?char)\s+(\w+)\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]\s*;',body)
        w=re.search(r'(?:^|(?<=[;:\n}]))[ \t]*(?!virtual|return|typedef|friend|using|static)(?:(?:const |unsigned |struct |class )*\w+\s*\*+\s*|(?:unsigned |signed )?(?:int|long)\s+)\w+\s*;[^\n]*',body)
        if a and (not w or a.start()<w.start()):
            n=int(a[3],0)-4
            if n>=0: out.append(z[:m.end()]+body[:a.start()]+('%s %s[0x%x];'%(a[1],a[2],n) if n else '')+body[a.end():]+z[e:])
        elif w: out.append(z[:m.end()]+body[:w.start()]+body[w.end():]+z[e:])
        else:      # an empty stand-in: 1 byte plus pads becomes 4
            p=re.sub(r'\b((?:unsigned )?char)\s+(\w+)\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]\s*;',lambda k:k[0] if int(k[3],0)<3 else ('%s %s[0x%x];'%(k[1],k[2],int(k[3],0)-3) if int(k[3],0)>3 else ''),z)
            if p!=z: out.append(p)
    for z in list(out) or [t]:          # packed stand-in
        m=re.search(r'^[ \t]*(class|struct)\s+%s\b[^;{]*\{'%C,z,re.M)
        if m and '#pragma pack' not in z:
            e=z.index('};',m.end())+2; out.append(z[:m.start()]+'#pragma pack(push,1)\n'+z[m.start():e]+'\n#pragma pack(pop)'+z[e:])
    return out
