"""iptr2.py rows ... : iptr.py's rename, and the table gets retail's one slot: the made-up first virtual goes, the base class has its virtual
destructor (0x00A01C10), so the class has its implicit one. Proof: every row function of the object equal under the renames, the table has the one
slot ??_G of the class, and that ??_G copy against its home row."""
from iptr import *
VF=re.compile(r'[ \t]*virtual\s+(?:void|int)\s+\w+\s*\(\s*(?:void)?\s*\)\s*(?:const\s*)?;[^\n]*\n')
def block(t,head):
    m=re.search(head+r'[^{;]*\{',t)
    if not m: return None
    d=0
    for i in range(m.end()-1,len(t)):
        if t[i]=='{': d+=1
        elif t[i]=='}':
            d-=1
            if not d: return m.start(),m.end(),i
def slots(t):
    bases=set()
    for m in list(re.finditer(r'template<> class (CIntelligentPointer<(?:const )?\w+>)\s*:\s*public\s+(\w+)',t)):
        b=block(t,re.escape(m.group(0)))
        body=t[b[1]:b[2]]; nb=VF.sub('',body,1)
        if nb==body:
            if 'virtual' in re.sub(r'virtual\s+~','',body): raise class_edit.No('another virtual in '+m.group(1))
            bases.add(m.group(2)); continue
        t=t[:b[1]]+('\n' if not nb.startswith('\n') and '\n' not in body[:body.find(nb[:5])+1 if nb else 0] else '')+nb+t[b[2]:]; bases.add(m.group(2))
    for bn in sorted(bases):
        b=block(t,r'\b(?:struct|class)\s+%s\s*'%bn)
        if not b: continue                      # the shared header's own class
        body=t[b[1]:b[2]]
        has=re.search(r'(virtual\s+)?~%s\s*\('%bn,body)
        if has and has.group(1) and not VF.search(body): continue
        if not VF.search(body): raise class_edit.No('no made-up virtual in '+bn)
        if has:
            nb=VF.sub('',body,1)
            if not has.group(1): nb=nb.replace('~%s'%bn,'virtual ~%s'%bn,1)
        else: nb=VF.sub('    virtual ~%s();                          // 0x00A01C10\n'%bn,body,1)
        t=t[:b[1]]+nb+t[b[2]:]
    for m in reversed(list(re.finditer(r'template<> class CIntelligentPointer<((?:const )?\w+)>\s*:',t))):
        if m.group(1) not in SMALL: continue
        b=block(t,re.escape(m.group(0))); e=t.index(';',b[2])+1; e=t.index('\n',e)+1
        t=t[:b[0]]+'#pragma optimize("s",on)      // the deleting destructor of this class is compiled for size (%s)\n'%SMALL[m.group(1)]+t[b[0]:e]+'class CBaseObject;\n#pragma optimize("",on)\n'+t[e:]
    return t
SMALL={}
for _a,(_n,_c) in RT.items():
    _h=rowsof.get(_n.replace('??_7','??_G').replace('6B@','UAEPAXI@Z'),[])
    if len(_h)==1 and pe.read(int(_h[0],16),30)[21:22]==b'\x59': SMALL[_c[20:-1]]=_h[0]
def leaf(a,o0,o1):
    """the row functions of the object are equal under one consistent renaming"""
    m={}
    for r in U_cov.get(a,[a]):
        n=selfn[r]; f=func(o0,n)
        if not f: return False,m,'no '+n
        sec=f[0]; k=bl(n)
        want=[s for s in o1.syms.values() if s[1]>0 and s[3] in(2,3) and bl(s[0])==k]
        if not want:
            c=[s for s in o1.syms.values() if s[1]>0 and s[4] and s[0].split('@')[:2]==n.split('@')[:2]]
            if len(c)!=1: return False,m,'own function gone: '+n
            nn=c[0][0]; m[n]=nn
        else: nn=want[0][0]
        g=func(o1,nn)
        A=o0.data(f[0])[f[1]:f[2]]; B=o1.data(g[0])[g[1]:g[2]]
        if A!=B: return False,m,'code of %s differs'%n
        ra,rb=relocs(o0,n),relocs(o1,nn)
        if [(x[0],x[2]) for x in ra]!=[(x[0],x[2]) for x in rb]: return False,m,'relocations differ'
        for x,y in zip(ra,rb):
            if x[1].startswith(('$','.')) : continue
            if m.setdefault(x[1],y[1])!=y[1]: return False,m,'two names for '+x[1]
    return True,{k:v for k,v in m.items() if bl(k)!=bl(v)},''
U_cov={}
def check2(a,d,tag='iptr2'):
    try: t=slots(make(a,d))
    except class_edit.No as e: return 'hand',str(e),{},[]
    o,e=compile(a,t,tag)
    if not o: return 'hand','does not compile: '+' | '.join(x[-120:] for x in e),{},[]
    ok,m,why=leaf(a,obj(a),o); notes=[]
    if not ok: return 'hand',why,m,[]
    for x,v in d.items():
        n,c=RT[next(iter(v))]
        s=[y for y in o.syms.values() if y[0]==n and y[1]>0]
        if not s: notes.append('no copy of '+n); continue
        R=[o.syms[i][0] for ra,i,rt in o.relocs(s[0][1])]
        G=n.replace('??_7','??_G').replace('6B@','UAEPAXI@Z')
        if R!=[G]: notes.append('table slots %s'%R)
        h=rowsof.get(G,[])
        if len(h)==1: notes.append('%s %s'%(cmp_obj(o,G,int(h[0],16)),G))
    return 'auto','',m,notes
def cmp_obj(o,n,va):
    import copies
    copies._o['tmp']=o; return ' '.join(copies.cmp('tmp',n,va))
if __name__=='__main__':
    P=plan()
    for a in sys.argv[1:]:
        r=check2(a,P[a]); print(a,r[0],r[1],len(r[2]),r[3])
