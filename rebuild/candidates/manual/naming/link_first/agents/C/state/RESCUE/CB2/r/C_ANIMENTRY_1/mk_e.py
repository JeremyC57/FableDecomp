# mk_e.py : e/ROW.cpp of every row of the kit (the three homes keep their texts): head comment of HEAD mended, body from hand.py / v/, switches of the header rows
import os,sys,re
sys.argv=['x','']; sys.path.insert(0,os.environ['L']+'/r/C_ANIMENTRY_1'); import tri
from hand import T
A=tri.A; V=A+'v/'; ROWS=open(A+'in_all.txt').read().split(); HOMES={'00450bba','00471a09','005dcf70'}
OUT={'005e3c60':'005e3c60_q3','005dd440':'005dd440_q','005e38c0':'005e38c0_q','00843a80':'00843a80_a'}
BOTH={'005e0e70','005e10b0','005e1cb0','005e21f0','005e2770','005e2c20','005e2fb0'}
NOTE='// The copies of ~CAnimationEntry and of the assignment in this object equal their homes 0x00450BBA and 0x00471A09.\n'
def cut(c,a,b='',must=True):
    n=c.count(a); assert n==1 or not must,(n,a); return c.replace(a,b)
def raw(a): p=[f for f in tri.tl.FL if f.endswith('_%s.cpp'%a)][0]; return tri.tl.head(p)
def head(t):
    L=t.split('\n'); i=0
    while i<len(L) and L[i].startswith('//'): i+=1
    return '\n'.join(L[:i])+'\n'
SELF=dict(tri.SELF); SELF['005e1020']='??$swap@U?$pair@KVCAnimationEntry@@@std@@@std@@YIXAAU?$pair@KVCAnimationEntry@@@0@0@Z'
SELF['005e2100']='??$__unguarded_partition@PAU?$pair@KVCAnimationEntry@@@std@@U12@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@0U10@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@Z'
SELF['005e3c60']='?resize@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXI@Z'
for a in ROWS:
    if a in HOMES: continue
    t=raw(a)
    if 'src/compiled' in t: open(A+'e/%s.cpp'%a,'w',encoding='latin-1').write(t); print(a,'thin, as at HEAD'); continue
    if a in T or a in OUT:
        c=head(t); b=open(V+OUT[a]+'.cpp').read() if a in OUT else ''.join(T[a])
        c=re.sub(r'(?m)^// Leaf: .*$',lambda m:'// Leaf: '+SELF[a] if a in SELF else m[0],c)
        if a=='005e0e20': c=cut(c,"with the CIVCountedPointer operator= inlined (`if (p != o.p) { Release(); p = o.p;\n// if (p) ++p->count; }`)","with the counted pointer's operator= expanded"); c=cut(c,'// Retail:','// Leaf: %s\n// Retail:'%SELF[a])
        if a=='005e1740':
            i=c.index('// Model:'); c=c[:i]; c=cut(c,"The retail","The retail",False)
        if a=='005e1820':
            i=c.index('// Local base model'); c=c[:i]
        if a=='005e18b0': c=cut(c," Element model from the landed\n// std::fill @ 0x005E1820 (Ego_r.pdb CAnimationEntry)."," The element is std::fill's\n// 0x005E1820 (Ego_r.pdb CAnimationEntry).")
        if a=='005e32f0':
            i=c.index('// Model:'); j=c.index('// Shape:'); c=c[:i]+c[j:]; c=cut(c,'same-TU noinline helper\n//   bodies (auto_inline off) let','the helpers\' bodies are\n//   visible and out of line, which lets')
        if a=='005e3b50': c=cut(c,"CAnimationEntry as in the landed 0x005E36B0","CAnimationEntry is engine/CAnimationEntry.h"); c=cut(c,"/Gr algorithm TU written as explicit\n//   __fastcall: first","/Gr algorithm TU: first")
        if a=='005e38c0': c=cut(c,'// Flags:\n','',False)
        if a=='005e3c60':
            i=c.index(', written as a\n// Release() on the pointee'); c=c[:i]+'''.
//   The two-argument resize, _M_fill_insert and _M_insert_overflow stand visible in this object and are called, as in Fable.exe: so the
//   compiler sees that nobody keeps the temporary's address, and its component pointer is loaded straight into ecx. Their copies equal
//   their homes 0x005E39E0, 0x005E32F0 and 0x005E31F0.
'''
        if a=='005dd440': c+="// Shape: Anims.resize(count) is vector's one-argument resize, expanded; the two-argument one, _M_fill_insert and _M_insert_overflow stand visible\n//   in this object and are called (homes 0x005E39E0, 0x005E32F0, 0x005E31F0): so the compiler sees that nobody keeps the temporary's address.\n"
        if a=='00843a80':
            c=cut(c,",\n//   modelled locally because the engine headers are flat (no vptr hierarchy, no member functions)","",False)
        u=c+b
    else:
        c=head(t); b=t[len(c):]; assert '#include "engine/CAnimationEntry.h"' in b,a
        if a in BOTH:
            for x in ('CANIMATIONENTRY_SEAT_ASSIGN_PASS27','CANIMATIONENTRY_ASSIGN_SIZE_BODY','CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE'): b=b.replace('#define FABLE_RETAIL_%s\n'%x,'')
            add=[x for x in ('CIVCOUNTEDPOINTER_ASSIGN','CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE','CANIMATIONENTRY_SIZE_BODIES') if '#define FABLE_RETAIL_%s\n'%x not in b]
        else: add=['CANIMATIONENTRY_DTOR_SIZE_BODY']
        i=b.index('#include'); 
        if '\n#define' in b[i:] and b[:i].count('#define')==0: i=b.index('\n#define',i)+1; i=b.index('\n#include',i)+1
        u=c+b[:i]+''.join('#define FABLE_RETAIL_%s\n'%x for x in add)+b[i:]
    open(A+'e/%s.cpp'%a,'w',encoding='latin-1').write(u if u.endswith('\n') else u+'\n'); print(a,'written')
