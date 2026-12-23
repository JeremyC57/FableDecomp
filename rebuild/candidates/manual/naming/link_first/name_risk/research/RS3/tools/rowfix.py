"""rowfix.py: the in-place edit of a row whose own class models give a wrong class table.
plan(row, [(table, retail address)]) -> dict(status auto/hand, why, new text, notes). The class bodies in the row keep their data and functions; their
virtual declarations are replaced by retail's list (tools/block.py), stand-in names that the code calls are renamed by slot."""
from plan0 import *; from block import *; from gdel import *; from refs import REFS; from poly import prelude, save as savepoly
VIR=re.compile(r'\bvirtual\b')
def ns_of(t,pos):
    """namespaces / classes open at pos"""
    st=[];i=0
    for m in re.finditer(r'\b(namespace|class|struct)\s+(\w+)?[^;{}()=]*\{|\{|\}',t[:pos]):
        if m.group(0)=='}':
            if st: st.pop()
        else: st.append((m.group(1),m.group(2)) if m.group(1) else (None,None))
    return [x for x in st]
def members(t,a,b):
    """statements at depth 1 of a class body t[a:b] (a behind the brace): (start,end,text)"""
    out=[];i=a;s=a;d=0;p=0
    while i<b:
        c=t[i]
        if c=='(' : p+=1
        elif c==')': p-=1
        elif c=='{': d+=1
        elif c=='}':
            d-=1
            if d==0 and p==0:
                j=i+1
                m=re.compile(r'\s*;').match(t,j,b)
                w=t[s:i+1]
                if re.match(r'\s*(class|struct|union|enum|typedef)\b',w) and not re.search(r'\)\s*(const)?\s*(:[^{]*)?\{',w[:w.index('{')+1]): 
                    e=t.find(';',j,b); i=(e if e>=0 else b-1)
                elif m: i=m.end()-1
                out.append((s,i+1,t[s:i+1])); s=i+1
        elif c==';' and d==0 and p==0: out.append((s,i+1,t[s:i+1])); s=i+1
        elif c==':' and d==0 and p==0 and re.match(r'\s*(public|private|protected)\s*$',t[s:i]) and t[i+1:i+2]!=':': out.append((s,i+1,t[s:i+1])); s=i+1
        elif c=='#' and d==0:
            e=t.find('\n',i,b); e=b if e<0 else e
            out.append((s,e,'#'+t[i:e])); i=e-1; s=e
        i+=1
    return out
NAME=re.compile(r'(~?\w+|operator\s*(?:\(\)|[^\s\w(]+|\w[\w \t*]*?))\s*\(')
def fname(d):
    d=re.sub(r'__declspec\s*\([^)]*\)','',d); m=re.search(r'operator\s*\(\s*\)',d)
    if m: return 'operator()'
    m=NAME.search(d); return re.sub(r'\s+',' ',m.group(1)) if m else None
def nargs(d):
    m=re.search(r'\((.*)\)',d[d.index(fname(d).split('(')[0]) if fname(d) else 0:].split('{')[0],re.S)
    if not m: return -1
    a=m.group(1).strip(); return 0 if a in('','void') else len(tsplit(a))
from common import objpath
class Hand(Exception): pass
RETRY=set(open(ME+'work/retry.txt').read().split()) if os.path.exists(ME+'work/retry.txt') else set()
def ldefs(t):
    o={}
    for m in re.finditer(r'\b(class|struct)\s+(?:__declspec\([^)]*\)\s*)?(\w+)\b(?!\s*[<>,])([^;{}()=]*)\{',t):
        i=m.end();d=1
        while i<len(t) and d: d+=(t[i]=='{')-(t[i]=='}');i+=1
        if m.group(2) not in o: o[m.group(2)]=(m.start(),m.end()-1,i,m.group(3).strip())
    return o
def lscope(t,pos): return [x[1] for x in ns_of(t,pos) if x[1]]
def isclass(q): return any(q in F for F in FULL)
def wrap(raw,l,c):
    """put the local class l into the namespace (or outer class) of its true class c"""
    t=nocom(raw); d=ldefs(t)[l]; sc=c.split('::')[:-1]; e=re.compile(r'\s*;').match(t,d[2]); e=e.end() if e else d[2]
    s0=d[0]; m=re.search(r'template\s*<[^;{}]*>\s*$',t[:s0]); 
    if m: raise Hand('template '+l)
    if any(isclass('::'.join(sc[:i])) for i in range(1,len(sc)+1)):
        if len(sc)>1: raise Hand('nested in '+'::'.join(sc))
        if re.search(r'\b'+sc[0]+r'\b',t): raise Hand('outer class %s is already in the row'%sc[0])
        return raw[:s0]+'class %s { public:\n'%sc[0]+raw[s0:e]+'\n};\ntypedef %s %s;'%(c,l)+raw[e:]
    fw=re.compile(r'^[ \t]*(class|struct)\s+'+l+r'\s*;[ \t]*\n',re.M)
    had=[m.span() for m in fw.finditer(t[:s0])]
    r=raw[:s0]+'namespace '+' { namespace '.join(sc)+' {\n'+raw[s0:e]+'\n'+'} '*len(sc)+'using %s;'%c+raw[e:]
    for a,b in had[::-1]: r=r[:a]+'namespace %s { %s } using %s;\n'%(' { namespace '.join(sc),raw[a:b].strip(),c)+r[b:] if len(sc)==1 else r
    return r
def rename(raw,a,b,clo):
    t=nocom(raw)
    if re.search(r'\b'+b+r'\b',t): 
        if b in ldefs(t): raise Hand('%s would become %s, which the row has too'%(a,b))
    if any(body(clean(x),b) for x in clo):                  # the header's class takes the place of the local one
        D=ldefs(t)
        if a not in D or not any(re.search(r'\bvirtual\b',clean(x)[p[1]:p[2]]) or p[3] for x in clo for p in body(clean(x),b)): raise Hand('%s is the stand-in of %s, which an included header defines'%(a,b))
        e=re.compile(r'\s*;').match(t,D[a][2]).end(); raw=raw[:D[a][0]]+raw[e:]; t=nocom(raw)
    o=[];last=0
    for m in re.finditer(r'\b'+a+r'\b',t): o.append(raw[last:m.start()]+b); last=m.end()
    return ''.join(o)+raw[last:]
def names_pass(o,raw,wrong,notes):
    """stand-in names and namespaces of the table classes and their local bases -> (text, [(table name now, address)])"""
    clo=closure(SRC[o])[1:]; out=[]
    for tab,a in wrong:
        c=chain(a); n=pdbcls(a)
        if not n: out.append((tab,a)); continue
        loc=tab[4:].split('@@6B')[0].split('@'); t=nocom(raw); D=ldefs(t); y=n.split('::')[-1]
        if loc[0] not in D and not (loc[0]!=y and y in D): out.append((tab,a)); continue
        if loc[0]!=y and loc[0] in D:
            raw=rename(raw,loc[0],y,clo); notes.append('class %s renamed to %s'%(loc[0],y)); t=nocom(raw); D=ldefs(t)
        ch=chain_of(n); x=y
        for _ in range(12):
            bc=D[x][3] if x in D else ''; m=re.match(r':\s*(?:virtual\s+)?(?:public\s+|private\s+|protected\s+)?((?:\w+::)*\w+)',bc)
            if not m: break
            b=m.group(1).split('::')[-1]; last={q.split('::')[-1]:q for q in ch}
            if b not in last:
                f=re.search(r'_([0-9a-f]{8})',b); ok=None
                if f:
                    r=rowname(f.group(1)); r2=re.match(r'\?\?[01]((?:\w+@)+)@',r or ''); q='::'.join(r2.group(1)[:-1].split('@')[::-1]) if r2 else None
                    if q in ch[1:]: ok=q
                if not ok or b not in D: break
                raw=rename(raw,b,ok.split('::')[-1],clo); notes.append('base %s is %s (row %s: %s)'%(b,ok,f.group(1),r)); t=nocom(raw); D=ldefs(t); b=ok.split('::')[-1]
            x=b
        for q in ch:
            l=q.split('::')[-1]
            if l not in D: continue
            sc=lscope(t,D[l][0])
            if sc==q.split('::')[:-1]: continue
            if sc: raise Hand('%s is in the wrong scope (%s)'%(q,'::'.join(sc)))
            raw=wrap(raw,l,q); notes.append('%s put into %s'%(l,'::'.join(q.split('::')[:-1]))); t=nocom(raw); D=ldefs(t)
        out.append(('??_7'+scope(n)+'@@6B@',a))
    return raw,out
TARG={'V':'class','U':'struct'}
def ptr_type(sc):
    m=re.fullmatch(r'\?\$CIntelligentPointer@(\$\$CB)?([VU])((?:\w+@)+)@',sc)
    if not m: return None
    q='::'.join(m.group(3)[:-1].split('@')[::-1]); return ('const ' if m.group(1) else '')+q,m.group(2),q
def pointer_pass(o,raw,wrong,notes):
    """stand-in classes of CIntelligentPointer<T>"""
    rest=[];todo=[]
    for tab,a in wrong:
        c=chain(a); T=ptr_type(c[0]) if c and c[1]==0 and c[0] else None
        if T: todo.append((tab,a,T))
        else: rest.append((tab,a))
    if not todo: return raw,rest
    t=nocom(raw); D=ldefs(t); seen={}
    headtpl=any(re.search(r'template\s*<\s*class\s+\w+\s*>\s*class\s+CIntelligentPointer\b',clean(x)) for x in closure(SRC[o])) 
    for tab,a,(T,k,q) in todo:
        l=tab[4:].split('@@6B')[0].split('@')[0]
        if l.startswith('?$'):
            seen.setdefault(T,l); continue
        if T in seen and seen[T]!=l: raise Hand('two local classes for CIntelligentPointer<%s>'%T)
        seen[T]=l
        if l not in D: raise Hand('pointer class %s is not in the row'%l)
        if not re.match(r':\s*(public\s+)?CBaseIntelligentPointer\s*$',D[l][3]): raise Hand('pointer class %s has the base %s'%(l,D[l][3]))
        if lscope(t,D[l][0]): raise Hand('pointer class %s sits in a scope'%l)
    if len({s for s in seen.values()})<len(seen) and any(not s.startswith('?$') for s in seen.values()): raise Hand('one local pointer class for several retail classes')
    # the local base
    def fixvirt(raw,l,dt):
        t=nocom(raw); d=ldefs(t)[l]; ms=members(t,d[1]+1,d[2]-1); ed=[]; did=False
        has=[w for _,_,w in ms if VIR.search(w) and '~' in w]
        for a,b,w in ms:
            while a<b and t[a] in ' \t\r\n': a+=1
            if VIR.search(w) and '(' in w and '~' not in w:
                if '{' in w and w[w.index('{'):].strip('{} \n;'): raise Hand('virtual function with a body in '+l)
                ed.append((a,b,'' if did or has or not dt else 'virtual ~%s();'%l)); did=True
            elif dt and '~'+l in w and not VIR.search(w): 
                if '{' in w: ed.append((a,b,'virtual '+raw[a:b])); has=[1]
                else: ed.append((a,b,''))
        if dt and has: ed=[(a,b,x) if not x.startswith('virtual ~%s();'%l) else (a,b,'') for a,b,x in ed]
        for a,b,x in sorted(ed,reverse=True): raw=raw[:a]+x+raw[b:]
        if dt and not did and not has: raise Hand('no place for the destructor of '+l)
        return raw
    if 'CBaseIntelligentPointer' in D:
        d=D['CBaseIntelligentPointer']; w=t[d[1]:d[2]]
        if not re.search(r'virtual\s+~',w) or any(VIR.search(x) and '~' not in x for _,_,x in members(t,d[1]+1,d[2]-1)): raw=fixvirt(raw,'CBaseIntelligentPointer',True); notes.append('CBaseIntelligentPointer: slot 0 is the destructor')
    elif not any(body(clean(x),'CBaseIntelligentPointer') for x in closure(SRC[o])[1:]): raise Hand('no CBaseIntelligentPointer')
    for T,l in seen.items():
        if l.startswith('?$'): 
            t=nocom(raw)
            for m in re.finditer(r'template\s*<[^<>;{}]*>\s*(class|struct)\s+CIntelligentPointer\b[^;{}]*\{',t):
                i=m.end();dd=1
                while dd: dd+=(t[i]=='{')-(t[i]=='}');i+=1
                w=re.sub(r'virtual\s+void\s+v\d+\s*\(\s*\)\s*;','',raw[m.end():i]); raw=raw[:m.end()]+w+raw[i:]; break
            continue
        raw=fixvirt(raw,l,False); t=nocom(raw); d=ldefs(t)[l]; e=re.compile(r'\s*;').match(t,d[2]).end()
        new='CIntelligentPointer'; q=T.replace('const ',''); bodyt=re.sub(r'\b'+l+r'\b',new,raw[d[1]:e])
        key=t[d[0]:].split()[0]
        head='template <class T> class CIntelligentPointer;\n'
        fwd=[]; ns=q.split('::')[:-1]; f0='class %s;'%q.split('::')[-1]
        for x in ns[::-1]: f0='namespace %s { %s }'%(x,f0)
        text_='%s%s\ntemplate <> class CIntelligentPointer<%s> : public CBaseIntelligentPointer { public:'%(head,f0,T)+bodyt[1:]
        post='' if l==new else '\ntypedef CIntelligentPointer<%s> %s;'%(T,l)
        tail=raw[e:]; pre=raw[:d[0]]
        if l==new:
            tail=re.sub(r'\bCIntelligentPointer\b(?!\s*<)','CIntelligentPointer<%s>'%T,tail)
            pre=re.sub(r'(?m)^[ \t]*(class|struct)\s+CIntelligentPointer\s*;[ \t]*\n','',pre)
        if l!=new: tail=re.sub(r'\b'+l+r'\s*::\s*(~?)\s*'+l+r'\b','CIntelligentPointer<%s>::\\1CIntelligentPointer'%T,tail)
        if 'ptrsize' in OPT[o] and text_.count('template <> class'): i_=text_.index('template <> class'); text_=text_[:i_]+'#pragma optimize("s",on)   // retail compiled this deleting destructor for size\n'+text_[i_:]+'\n#pragma optimize("",on)'; notes.append('size pragma round the pointer class')
        raw=pre+text_+post+tail; headtpl=True; notes.append('%s is CIntelligentPointer<%s>'%(l,T))
    return raw,rest
def dtor_form(c,chain_,sl0):
    """'decl' | 'inline' | why not, for the destructor of c in a unit that must give retail's ??_G bytes"""
    calls,st,n=gdel(sl0['addr']); nm=[rowname(x) for x in calls]
    own='??1'+scope(c)+'@@'
    if not calls: return 'inline'
    if len(calls)>1: return 'members'
    if nm[0].startswith(own): return 'decl'
    for b in chain_[1:]:
        if nm[0].startswith('??1'+scope(b)+'@@'): return 'inline'
    if nm[0].startswith('??1'): return 'members'
    return 'decl?' 
def smallg(a):
    d=pe.read(int(a,16),90); i=d.find(b'\xc2\x04\x00'); return i>4 and b'\xe8' in d[:i] and d[i-4]==0x59
SH={}
def psize(t,D,l):
    """size of the data of a local class behind its vptr when it is only arrays and words, else None"""
    n=0
    for a,b,w in members(t,D[l][1]+1,D[l][2]-1):
        w=re.sub(r'\s+',' ',w).strip().rstrip(';')
        if '(' in w and '[' not in w or not w or re.match(r'(public|private|protected)\s*:$',w) or '(' in w and '{' in w or VIR.search(w): continue
        m=re.match(r'(?:public:|private:|protected:)?\s*(unsigned char|char|unsigned long|long|int|unsigned int|bool|float)\s+\w+\s*(?:\[([^\]]+)\])?$',w)
        if m:
            z=1 if 'char' in m.group(1) or m.group(1)=='bool' else 4
            try: k=int(eval(m.group(2),{})) if m.group(2) else 1
            except Exception: return None
        elif re.search(r'\*\s*\w+$',w): z,k=4,1
        else: return None
        n=(n+z-1)//z*z+z*k
    return n
def chk_header(t,D,l,c,pr_,notes,derived=()):
    M,I,h=pr_
    dn={m.group(2) for m in re.finditer(r'\b(class|struct)\s+(\w+)\b(?!\s*[<>,])[^;{}()=]*\{',h)}
    clash=[x for x in D if x in dn and x!=l]
    also=[]
    for x in clash:
        if lscope(t,D[x][0]): raise Hand('base header %s also defines %s'%(I[-1],x))
        rest=t[:D[x][0]]+t[D[x][2]:]
        for a,b,m in members(t,D[x][1]+1,D[x][2]-1):
            f=fname(m) if '(' in m else (re.search(r'(\w+)\s*(\[[^\]]*\])?\s*(:\s*\d+\s*)?;$',m) or [None,None])[1]
            if not f or f in(x,'~'+x): continue
            if re.search(r'(->|\.|::)\s*'+re.escape(f)+r'\b',rest) and not re.search(r'\b'+re.escape(f)+r'\b',h): raise Hand('base header %s also defines %s, whose member %s the row uses'%(I[-1],x,f))
        if re.search(r'\b%s\s*::\s*~?\w+\s*\('%x,rest): raise Hand('base header %s also defines %s, of which the row is a function'%(I[-1],x))
        also.append(x)
    if also: notes.append('also from the header: '+' '.join(also))
    br,e=D[l][1],D[l][2]; w=t[br:e]
    if re.search(r'\b%s\s*\([^)]*\)\s*(:|\{)'%l,w) and not re.search(r'\b%s\s*\([^)]*\)\s*(:|\{)'%l,h): raise Hand('the row expands the constructor of %s inline: header opt-in to choose'%l)
    for a,b,m in members(t,br+1,e-1):
        f=fname(m) if '(' in m else (re.search(r'(\w+)\s*(\[[^\]]*\])?\s*(:\s*\d+\s*)?;$',m) or [None,None])[1]
        if not f or f in(l,'~'+l) or VIR.search(m): continue
        if re.search(r'\b'+re.escape(f)+r'\b',t[:D[l][0]]+t[e:]) and not re.search(r'\b'+re.escape(f)+r'\b',h): raise Hand('the row uses %s::%s, which the header names otherwise'%(l,f))
    z=psize(t,D,l); hs=[int(x,0) for x in re.findall(r'sizeof\(%s\)\s*==\s*(0x[0-9a-fA-F]+|\d+)'%l,'\n'.join(clean(INC+i) for i in I))]
    packed=bool(re.search(r'#\s*pragma\s+pack\s*\(\s*(push\s*,\s*)?1\s*\)',t)) or bool(re.search(r'\bnew\b',t))
    def firstchar():                                          # first data of a derived class that is not sure to be 4-aligned
        for x in D:
            if not re.match(r':[^,]*\b'+l+r'\s*$',D[x][3]): continue
            for a,b_,m in members(t,D[x][1]+1,D[x][2]-1):
                m2=re.sub(r'^\s*(public|private|protected)\s*:','',m).strip()
                if VIR.search(m) or re.match(r'(typedef|friend|enum|class|struct|static)\b',m2) or '(' in m2 or not m2: continue
                if not re.match(r'(unsigned\s+)?(long|int|float)\b|[\w:<>, ]+\*\s*\w+\s*(\[[^\]]*\])?;$',m2): return True
                break
        return False
    if z is not None and hs and (not 0<=z+4-hs[-1]<4 or z+4!=hs[-1] and (packed or firstchar())):
        delta=hs[-1]-(z+4); todo_=[x for x in D if re.match(r':[^,]*\b'+l+r'\s*$',D[x][3])]; SH.clear(); why='size of the local %s is 0x%x, the header has 0x%x'%(l,z+4,hs[-1])
        if re.search(r'\b(new|sizeof)\b',t) and not todo_: raise Hand(why)
        while todo_:
            x=todo_.pop(); fm=None
            if any(q.startswith('#') for _,_,q in members(t,D[x][1]+1,D[x][2]-1)): raise Hand(why)
            for a,b_,m in members(t,D[x][1]+1,D[x][2]-1):
                m2=re.sub(r'^\s*(public|private|protected)\s*:','',m)
                if VIR.search(m) or re.match(r'\s*(typedef|friend|enum|class|struct|static)\b',m2) or '(' in m2 and '[' not in m2 or not m2.strip() or '{' in m2 and '(' in m2: continue
                fm=(a,b_,m); break
            if not fm and delta<0 and not [y for y in D if re.match(r':[^,]*\b'+x+r'\s*$',D[y][3])]:
                SH[x]=(D[x][1]+1,D[x][1]+1,' unsigned char _pad_0x%x[0x%x];   // the base ends at 0x%x \n'%(hs[-1],-delta,hs[-1]),None); continue
            if not fm:
                nx=[y for y in D if re.match(r':[^,]*\b'+x+r'\s*$',D[y][3])]; todo_+=nx
                if not nx and re.search(r'\bnew\s+'+x+r'\b|\bsizeof\s*\(\s*'+x+r'\b',t): raise Hand(why)
                continue
            q=re.match(r'\s*(?:(?:public|private|protected)\s*:)?\s*(?:unsigned\s+)?char\s+\w+\s*\[([^\]]+)\]\s*;$',fm[2])
            if not q:
                if delta<0:
                    a_=fm[0]
                    while t[a_] in ' \t\r\n': a_+=1
                    SH[x]=(a_,a_,'unsigned char _pad_0x%x[0x%x];   // the base ends at 0x%x\n    '%(hs[-1],-delta,hs[-1]),None); continue
                if True: raise Hand(why+'; the first member of %s is no pad'%x)
            try: n_=int(eval(q.group(1),{}))
            except Exception: raise Hand(why)
            if n_<delta: raise Hand(why+'; the pad of %s is too small'%x)
            i0=fm[0]+t[fm[0]:fm[1]].index('['); i1=t.index(']',i0); SH[x]=(i0,i1+1,'[0x%x]'%(n_-delta) if n_-delta else None,fm)
        notes.append('%s; pads of the derived classes moved by 0x%x'%(why,delta))
    return also
PRE={'engine/CCombatActionBase.h':['class CThing;','class CThingCreatureBase;','class CAnimationEntry;','class CSoundPair;','enum EActionRegisteredType;'],'engine/CTCCreatureModeManager.h':['#include "engine/ETCInterfaceType.h"']}
NOM={'FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26'}      # says EMode, both PDBs unsigned long
def filter_pass(raw,notes):
    t=nocom(raw); D=ldefs(t); f='CAnimFilterOfGroup'
    if f not in D or not re.search(f+r'\s*\(\s*const\s+CCharString\s*&\s*\w+\s*\)\s*(:[^{]*)?\{',t[D[f][1]:D[f][2]]): return None
    if re.search(r'\bSetGroup\b',t): return None
    gone=[x for x in (f,'CAnimFilterBase','CCharString','CCharStringData','CCRC') if x in D]
    rest=t
    for x in gone:
        e=re.compile(r'\s*;').match(t,D[x][2]).end(); rest=rest[:D[x][0]]+' '*(e-D[x][0])+rest[e:]
    if re.search(r'\b(m_pData|GetPString|m_length|m_string|m_hash|Calc)\b',rest): return None
    M=['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE','FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR']
    first=min(D[x][0] for x in gone); ed=[(D[x][0],re.compile(r'\s*;').match(t,D[x][2]).end(),'') for x in gone]
    ed.append((first,first,''.join('#define %s\n'%m for m in M if not re.search(r'#\s*define\s+'+m+r'\b',t))+'#include "fable_string.h"\n#include "engine/CAnimFilterOfGroup.h"\n'))
    for a,b,x in sorted(ed,key=lambda q:(q[0],q[1]),reverse=True): raw=raw[:a]+x+raw[b:]
    notes.append('CAnimFilterOfGroup, CCharString and CCRC from the shared headers'); return raw
OPT=C.defaultdict(set)                                          # work/opts.txt: row option (impl, fwd, dtorout), written by work/mkopts.py from the reasons in PROVEN
if os.path.exists(ME+'work/opts.txt'):
    for q_ in open(ME+'work/opts.txt').read().split('\n'):
        if q_: OPT[q_.split()[0]].add(q_.split()[1])
clean_=lambda x:re.sub(r'//[^\n]*','',x)
KEYROWS=set(open(ME+'work/keyrows.txt').read().split()) if os.path.exists(ME+'work/keyrows.txt') else set()
def argnames(decl,old):
    """the parameter names of the row's inline body go into the new declaration"""
    def args(x):
        i=x.index('(',x.index(fname(x))+len(fname(x))-1); d=0; out=[]; q=i+1
        for j in range(i,len(x)):
            if x[j] in '(<': d+=1
            elif x[j] in ')>':
                d-=1
                if d==0: out.append((q,j)); return out
            elif x[j]==',' and d==1: out.append((q,j)); q=j+1
        return out
    try: a,b=args(decl),args(old)
    except ValueError: return decl
    if len(a)!=len(b): return decl
    for (i,j),(k,l) in reversed(list(zip(a,b))):
        m=re.search(r'[\s*&](\w+)\s*$',old[k:l])
        if m and m.group(1) not in('int','long','char','bool','float','void','short','double','unsigned'): decl=decl[:j]+' '+m.group(1)+decl[j:]
    return decl
def plan(o,wrong):
    try: return plan_(o,wrong,None)
    except Hand as e:
        if 'CCharString' not in str(e): raise
        n=[]; raw=filter_pass(text(SRC[o]),n)
        if raw is None: raise
        r=plan_(o,[(x,a) for x,a in wrong if not x.startswith('??_7CAnimFilterOf')],raw); r['notes']=n+r['notes']; r['tabs']=r['tabs']+[(x,a) for x,a in wrong if x.startswith('??_7CAnimFilterOf')]; return r
def plan_(o,wrong,raw0):
    p=SRC[o]; raw=raw0 or text(p); notes=[]; res={'row':o,'src':p,'classes':[]}
    ptr=[(('??_7'+chain(a)[0]+'@@6B@'),a) for _,a in wrong if (chain(a) or [None])[0] and ptr_type(chain(a)[0]) and not chain(a)[1]]
    old=[a for _,a in wrong]
    raw,wrong=pointer_pass(o,raw,wrong,notes)
    raw,wrong=names_pass(o,raw,wrong,notes)
    res['tabs']=ptr+wrong
    if not wrong: res.update(new=raw,notes=notes); return res
    t=nocom(raw); D=ldefs(t); todo={}; drop={}; dropo=set(); shift={}; moremac=[]      # local class name -> (true class, slots)
    for tab,a in wrong:
        n=pdbcls(a)
        if not n or not RVT(n): raise Hand('no PDB class for the table at %08x'%a)
        loc=tab[4:].split('@@6B')[0].split('@')
        if loc[0] not in D: raise Hand('the class %s is not in the row (shared header or template)'%loc[0])
        if '@'.join(loc)!=scope(n):
            if loc[0]==scope(n).split('@')[0]: raise Hand('name: %s must become %s (namespace)'%('::'.join(loc[::-1]),n))
            raise Hand('name: %s is the stand-in of %s'%('::'.join(loc[::-1]),n))
        ch=chain_of(n); x=loc[0]; cur=n; seq=[(x,n)]
        last={c.split('::')[-1]:c for c in ch[1:]}
        while True:
            bc=D[x][3]; m=re.match(r':\s*(?:virtual\s+)?(?:public\s+|private\s+|protected\s+)?((?:\w+::)*\w+)',bc)
            if not m: break
            if ',' in re.sub(r'<[^>]*>','',bc): raise Hand('several bases of '+x)
            b=m.group(1).split('::')[-1]
            if b not in last:
                raise Hand('local base %s of %s is not a base in retail (%s)'%(b,x,' '.join(c.split('::')[-1] for c in ch[1:])))
            seq.append((b,last[b]))
            if b not in D: break
            x=b
        polyinc=seq[-1][0] not in D
        locs=[c for _,c in seq]
        own={it['rec'][1] for it in RVT(n) if it['rec'] and not it['rec'][4]}
        lack=sorted(own-set(locs)); 
        if polyinc:
            top=chain_of(seq[-1][1]); lack=[c for c in lack if c not in top]
            notes.append('base %s comes from a shared header'%seq[-1][0])
        if polyinc and (res['row'] in RETRY):
            pr_=prelude(seq[-1][1])
            if not isinstance(pr_,str): moremac+=[x for x in pr_[0] if x not in moremac and x not in NOM]
        if lack:
            i=max(i for i in range(len(seq)) if seq[i][0] in D)
            if i==0: raise Hand('needs base '+' '.join(lack))
            L_,cL=seq[i]; pr_=prelude(cL)
            if isinstance(pr_,str): raise Hand('needs base header %s: %s'%(cL,pr_))
            SH.clear(); al=chk_header(t,D,L_,cL,pr_,notes,[x for x,_ in seq[:i]]); drop[L_]=(cL,pr_); dropo.update(al); shift.update(SH)
            top=chain_of(cL); lack=[c for c in lack if c not in top]
            if lack: raise Hand('needs base '+' '.join(lack))
            seq=seq[:i+1]; notes.append('base %s from %s'%(L_,pr_[1][-1]))
        for i,(l,c) in enumerate(seq):
            if l not in D or l in drop: continue
            base=seq[i+1][1] if i+1<len(seq) else None
            if l in todo and todo[l][0]!=c: raise Hand('one local class for two')
            todo[l]=(c,base,slots_for(c,n),n)
    for l in list(todo)+list(drop):
        c=todo[l][0] if l in todo else drop[l][0]; sl=todo[l][2] if l in todo else slots_for(c,c)
        if not sl or not any(x['rec'] and x['rec'][4] for x in sl): continue
        for x in D:
            if x in todo or x in drop or x in dropo or not re.match(r':\s*(?:virtual\s+)?(?:public\s+)?(?:\w+::)*'+l+r'\s*$',D[x][3]): continue
            sc=lscope(t,D[x][0]); c2='::'.join(sc+[x]); 
            if c2 not in VT['Ego_r']:
                q=[y for y in VT['Ego_r'] if y.split('::')[-1]==x and c in chain_of(y)]; c2=q[0] if len(q)==1 else None
            if c2 and RVT(c2) and c in chain_of(c2) and len(chain_of(c2))>1 and chain_of(c2)[1]==c: todo[x]=(c2,c,slots_for(c2,c2),c2); notes.append('%s too: its base is abstract now'%x)
    # edits
    ed=[];dto=[];ren={};used=set();nested=C.defaultdict(set)
    simcache={}
    def sim(l):
        """old slot names of the local class: [(name,nargs)]"""
        if l in simcache: return simcache[l]
        if l not in D: return None
        m=re.match(r':\s*(?:public\s+|private\s+|protected\s+)?((?:\w+::)*\w+)',D[l][3]); v=[]
        if m:
            v=sim(m.group(1).split('::')[-1])
            if v is None: simcache[l]=None; return None
            v=list(v)
        for a,b,w in members(t,D[l][1]+1,D[l][2]-1):
            if VIR.search(w) and '(' in w:
                f=fname(w); k=('~',0) if f and f[0]=='~' else (f,nargs(w))
                if k in v: continue
                v.append(k)
        simcache[l]=v; return v
    for l,(c,base,sl,n) in todo.items():
        if sl is None: raise Hand('no slot list for '+c)
        s,br,e,bc=D[l]; ms=members(t,br+1,e-1); nb=len(slots_for(base,n)) if base else 0
        if any(w.startswith('#') for _,_,w in ms): raise Hand('preprocessor lines inside the class '+l)
        lines,u,prob=decls(c,sl,nb)
        if prob: raise Hand('; '.join(prob))
        olds=[(a,b,w) for a,b,w in ms if VIR.search(w) and '(' in w]
        bodies={}
        for a,b,w in olds:
            if '{' in w: bodies[(fname(w),nargs(w))]=raw[a:b][raw[a:b].index('{'):].strip()
        dt=[(a,b,w) for a,b,w in ms if (fname(w) or '')=='~'+l and '(' in w]
        hadv=('~',0) in (sim(l) or []) or any(VIR.search(w) for _,_,w in dt)     # the row already has a virtual destructor: its form stays
        d0=next((x for x in sl if x['rec'] and x['rec'][2]=='__vecDelDtor'),None)
        newl=[]
        for ln in lines:
            m=re.match(r'\s*virtual .*?~\w+\(\)( = 0)?;',ln)
            if m and d0:
                form=dtor_form(c,chain_of(c),d0) if d0['addr'] and d0['addr']!='00bfea08' else 'decl'
                res['classes'].append((l,c,form if not hadv else 'kept'))
                if hadv:
                    if dt: x_=raw[dt[0][0]:dt[0][1]].strip(); newl.append('    '+(x_ if VIR.search(x_) else 'virtual '+x_))
                    elif not base: newl.append(ln)
                    else: newl.append('    // slot 0: the implicit destructor, 0x'+d0['addr'].upper())
                    continue
                db=raw[dt[0][0]:dt[0][1]] if dt and '{' in dt[0][2] else None
                if db: body=db[db.index('{'):].strip().rstrip(';'); newl.append(ln.replace('();','() '+body,1)); notes.append('kept the row\'s own destructor body of '+l)
                elif 'dtorout' in OPT[o] and re.match(r'\?\?1'+scope(c)+'@@',slf.get(o,'')): newl.append(ln); dto.append(l)
                elif base and not re.search(r'(?<!->)(?<!\.)\b%s\s*::\s*~\s*%s\s*\(\s*\)\s*\{'%(l,l),t) and re.match(r'\?\?(_G|_E|1)'+scope(c)+'@@',slf.get(o,'')): newl.append('    // slot 0: the implicit destructor, 0x'+d0['addr'].upper())   # the row's own function is written from it
                elif re.search(r'\b%s\s*::\s*~\s*%s\s*\('%(l,l),t): newl.append(ln)
                elif form=='inline' and base and 'impl' in OPT[o]: newl.append('    // slot 0: the implicit destructor, 0x'+d0['addr'].upper())
                elif form=='inline': newl.append(ln.replace('();','() { }',1) if not m.group(1) else ln)
                else: newl.append(ln); 
                if form=='members' and not re.search(r'\b%s\s*::\s*~\s*%s\s*\('%(l,l),t): res.setdefault('debt',[]).append('the ??_G copy of %s differs from 0x%s: retail destroys members there'%(c,d0['addr'].upper()))
                continue
            f=None
            m=re.search(r'virtual (.*);\s+// slot',ln)
            if m:
                f=(fname(m.group(1)),nargs(m.group(1)))
                if f in bodies: ln=ln.replace(m.group(0),'virtual '+argnames(m.group(1).replace(' = 0',''),next(w for a,b,w in olds if '{' in w and (fname(w),nargs(w))==f))+' '+bodies.pop(f)+'  // slot',1)
            newl.append(ln)
        if not d0 and dt and '{' in dt[0][2]:                    # retail has no virtual destructor here: the row's own one stays, not virtual
            newl.append('    '+re.sub(r'^\s*virtual\s+','',raw[dt[0][0]:dt[0][1]].strip())); notes.append('the destructor of %s is not virtual in retail'%l)
        for a,b,w in ms:                                      # the same function declared without virtual
            if (a,b,w) in olds or (a,b,w) in dt or '(' not in w or 'static' in w: continue
            if any(re.search(r'virtual (.*);\s+// slot',ln) and (fname(re.search(r'virtual (.*);\s+// slot',ln).group(1)),nargs(re.search(r'virtual (.*);\s+// slot',ln).group(1)))==(fname(w),nargs(w)) for ln in lines):
                if '{' in w: raise Hand('%s::%s has a body in the row and is virtual in retail'%(l,fname(w)))
                a_=a
                while a_<b and t[a_] in ' \t\r\n': a_+=1
                ed.append((a_,b,''))
        bodies.pop(('~'+l,0),None)
        if any(b.strip('{} \n;') for b in bodies.values()): raise Hand('virtual function with a body that retail\'s list does not have: '+str(list(bodies)))
        # old slot names called outside
        ov=sim(l)
        if ov is None: 
            ov=[]
        for i,(f,na) in enumerate(ov):
            if f=='~' or i>=len(sl) or not sl[i]['rec']: continue
            nn=sl[i]['rec'][2]; nn='~' if nn=='__vecDelDtor' else nn
            if nn!=f: ren.setdefault(f,set()).add(nn)
        used|=u
        at=(olds or dt or [(br+1,br+1,'')])[0][0]
        cur='public' if t[s:s+6]=='struct' else 'private'
        for a,b,w in ms:
            if a>=at: break
            m=re.match(r'\s*(public|private|protected)\s*:$',w)
            if m: cur=m.group(1)
        # whitespace in front of the first old one stays
        k=at
        while k<e-1 and t[k] in ' \t\r\n': k+=1
        nl=raw.find('\n',at)
        if nl>=0 and re.match(r'[ \t]*//',raw[at:nl]) and nl<e-1: at=nl
        ed.append((at,at,'\n'+'\n'.join(newl)+'\n'+cur+':'))
        for a,b,w in olds+[x for x in dt if x not in olds]:
            ce=b; nl=raw.find('\n',b); 
            if nl>=0 and re.match(r'[ \t]*//',raw[b:nl]): ce=nl
            while a<b and t[a] in ' \t\r\n': a+=1
            ed.append((a,ce,''))
    if o in KEYROWS:                                          # struct in the row, class in the PDB: the names of functions that take it differ
        for l,(c,base,sl,n) in todo.items():
            s,br,e,bc=D[l]
            if t[s:s+6]!='struct': continue
            head=t[s:br]; h2=re.sub(r':\s*(?!public|private|protected|virtual)',': public ',re.sub(r'^struct\b','class',head)); ed.append((s,br+1,h2+'{ public:'))
            for m in re.finditer(r'\bstruct\s+'+l+r'\s*(?=;|[*&])',t): ed.append((m.start(),m.start()+6,'class'))
    # an abstract class cannot be made with new: the constructor's definition writes the table instead
    for l,(c,base,sl,n) in todo.items():
        if not any(x['rec'] and x['rec'][4] and x['rec'][2]!='__vecDelDtor' for x in sl or []) or not re.search(r'\bnew\s+'+l+r'\b',t): continue
        m=re.search(r'(?:namespace\s*\{\s*)?(?:static\s+)?(?:void|%s)\s*\*\s*(\w+)\s*\(\s*(?:void)?\s*\)\s*\{\s*return\s+new\s+%s\s*(?:\(\s*\))?\s*;\s*\}(\s*\})?'%(l,l),t)
        if not m or len(re.findall(r'\bnew\s+'+l+r'\b',t))!=1 or t[m.start():m.start()+9]=='namespace' and not m.group(2): raise Hand('the row makes the abstract class %s with new'%l)
        en=m.end() if t[m.start():m.start()+9]=='namespace' else m.end()-len(m.group(2) or '')
        cm=[w for a,b,w in members(t,D[l][1]+1,D[l][2]-1) if re.search(r'(?<![~\w])'+l+r'\s*\(\s*\)',w)]
        if cm and '{' in cm[0]: raise Hand('the row makes the abstract class %s with new'%l)
        if not cm: ed.append((D[l][2]-1,D[l][2]-1,'public:\n    %s();\n'%l))
        ed.append((m.start(),en,'%s::%s() { }   // the definition writes the table'%(l,l))); notes.append('constructor instead of new for the abstract '+l)
    # a new ??_G copy: retail compiled most def and game classes for size
    ob=open(objpath(o),'rb').read() if os.path.exists(objpath(o)) else b''
    for l,(c,base,sl,n) in todo.items():
        d0=next((x for x in sl or [] if x['rec'] and x['rec'][2]=='__vecDelDtor' and x['addr'] and x['addr']!='00bfea08'),None)
        if (c!=n and 'basesize' not in OPT[o]) or not d0 or ('??_G'+scope(c)+'@@').encode() in ob or not smallg(d0['addr']): continue
        s,br,e,bc=D[l]; pm=re.findall(r'#\s*pragma\s+optimize\s*\(\s*"(\w*)"\s*,\s*(on|off)',t[:s]); on=False
        for x,y in pm:
            if x=='' : on=False
            elif 's' in x and y=='on': on=True
        if on: continue
        if lscope(t,s) and any(isclass('::'.join(lscope(t,s)[:i])) for i in range(1,len(lscope(t,s))+1)): continue
        q=re.compile(r'\s*;').match(t,e); q=t.find('\n',q.end()) if q else -1; b0=t.rfind('\n',0,s)+1
        if q<0 or re.search(r'template',t[b0:s]): continue
        ed.append((b0,b0,'#pragma optimize("s",on)   // retail compiled the deleting destructor 0x%s for size\n'%d0['addr'].upper())); ed.append((q,q,'\n#pragma optimize("",on)')); res['size']=1
    for l,(c,pr_) in drop.items():
        e=re.compile(r'\s*;').match(t,D[l][2]); e=e.end() if e else D[l][2]
        if lscope(t,D[l][0]): raise Hand('base %s sits in a scope'%l)
        ed.append((D[l][0],e,''))
    for l in dropo:
        if l in todo or l in drop: raise Hand('%s is both edited and in the header'%l)
        e=re.compile(r'\s*;').match(t,D[l][2]); e=e.end() if e else D[l][2]; ed.append((D[l][0],e,''))
    for x,(i0,i1,txt_,fm) in shift.items():
        if txt_: ed.append((i0,i1,txt_))
        else:
            a_=fm[0]
            while t[a_] in ' \t\r\n': a_+=1
            q=re.match(r'(?:public|private|protected)\s*:\s*',t[a_:fm[1]]); ed.append((a_+(q.end() if q else 0),fm[1],''))
    if 'CModeStandBase' in drop:                                # the header's constructor takes CThing&, retail's name does too
        for m in re.finditer(r'\bCModeStandBase\s*\(\s*(&\s*)(?=\w+\s*\))',t): ed.append((m.start(1),m.end(1),''))
    if 'CCombatActionBase' in drop and re.search(r'\bCCombatActionBase\s*\(\s*CThingCreatureBase\s*\*',t[D['CCombatActionBase'][1]:D['CCombatActionBase'][2]]):   # the same: references in retail's name
        for m in re.finditer(r'(:\s*CCombatActionBase\s*\()([^;{}]*?)\)\s*(?=[,{\n])',t):
            for x in re.finditer(r'(?<![\w)&])&\s*(?=\w)',m.group(2)): ed.append((m.start(2)+x.start(),m.start(2)+x.end(),''))
    # calls of old names
    spans=[(D[l][1],D[l][2]) for l in todo]
    for f,ns in ren.items():
        if f is None: continue
        hits=[m.start() for m in re.finditer(r'\b'+re.escape(f)+r'\b',t) if not any(a<m.start()<b and any(x<=m.start()<y for x,y,_ in ed) for a,b in spans)]
        hits=[h for h in hits if not any(a<=h<b for a,b,_ in ed)]
        calls=[h for h in hits if re.search(r'(->|\.|::)\s*$',t[max(0,h-20):h])]
        if calls:
            others=[l for l in D if l not in todo and re.search(r'\b'+re.escape(f)+r'\s*\(',t[D[l][1]:D[l][2]])]
            if others or len(ns)>1 or '~' in ns: raise Hand('the code calls the stand-in %s (retail: %s)'%(f,' or '.join(sorted(ns))))
            for h in calls: ed.append((h,h+len(f),next(iter(ns))))
            notes.append('call renamed %s -> %s'%(f,next(iter(ns))))
    # types
    clo=closure(p)
    if raw0: clo=clo+[INC+'fable_string.h',INC+'engine/CAnimFilterOfGroup.h']
    alltext='\n'.join(clean(x) for x in clo)
    need=set()
    fw,nest,pr=forwards(used)
    if pr: raise Hand('; '.join(pr))
    addl=[]
    for line in fw:
        q=re.search(r'(template<.*?> )?(class|struct|union|enum) (\w+);',line); nm=q.group(3); key=q.group(2)
        ks={x for x in re.findall(r'\b(class|struct|union|enum)\s+'+nm+r'\b(?!\s*[*&])',alltext)}
        defs={x for x in re.findall(r'\b(class|struct|union|enum)\s+'+nm+r'\b[^;{}()]*\{',alltext)}
        if re.search(r'\btypedef\b[^;]*\b'+nm+r'\s*;',alltext) and not defs: notes.append('type %s is a typedef in the unit'%nm); res.setdefault('key',[]).append((nm,'typedef')); continue
        k2=defs or ks
        if k2 and key not in k2:
            res.setdefault('key',[]).append((nm,'the row says %s, retail %s'%('/'.join(sorted(k2)),key))); line=line.replace(key+' '+nm,sorted(k2)[0]+' '+nm)
        if q.group(1) and 'fwd' in OPT[o] and nm not in ('CIntelligentPointer',): addl.append(line); continue
        if q.group(1) and ks and (not line.startswith('namespace std') or re.search(r'\bnamespace\s+std\b|\bstd\s*::',alltext)): continue                       # a template the unit has already
        if line.startswith('enum') and defs and re.search(r'\benum\s+'+nm+r'\b[^;{}()]*\{',t) is None: continue
        addl.append(line)
    for o2,v in nest.items():
        nm=o2.split('::')[-1]
        for ln in v:
            q=re.search(r'(class|struct|enum) (\w+);',ln)
            if nm in D and nm not in drop and nm not in dropo:
                m=re.search(r'\b(class|struct|enum)\s+'+q.group(2)+r'\b',t[D[nm][1]:D[nm][2]]); k_=m.group(1) if m else q.group(1)
                if k_!='enum' or not m: ed.append((D[nm][1]+1,D[nm][1]+1,' public: %s %s; '%(k_,q.group(2))))
                continue
            if not re.search(r'\b(class|struct)\s+'+nm+r'\b[^;]*\{',alltext): raise Hand('type %s::%s: the outer class is not in the unit'%(o2,q.group(2)))
            if not re.search(r'\b(class|struct|enum)\s+'+q.group(2)+r'\b',alltext): raise Hand('type %s::%s is not declared in the outer class'%(o2,q.group(2)))
    first=min(D[l][0] for l in list(todo)+list(drop)+list(dropo)); pos=first
    # outermost scope in front
    st=[m for m in re.finditer(r'\b(namespace|class|struct)\b[^;{}()=]*\{',t[:first])]
    for m in st:
        d=1;i=m.end()
        while i<len(t) and d: d+=(t[i]=='{')-(t[i]=='}');i+=1
        if m.start()<first<i: pos=m.start();break
    pos=t.rfind('\n',0,pos)+1
    if drop:
        M=[];I=[]
        for c,pr_ in drop.values(): M+=[x for x in pr_[0] if x not in M]; I+=[x for x in pr_[1] if x not in I]
        M+=[x[4:] for x in sorted(OPT[o]) if x.startswith('mac:')]
        alld=set(re.findall(r'#\s*define\s+(\w+)',t)); inh={os.path.relpath(x,INC) for x in clo[1:]}
        both=[x for x in I if x in inh]
        if both: raise Hand('%s is included already without %s'%(both[0],' '.join(x for x in M if x not in alld)))
        pre=[y for x in I for y in PRE.get(x,[])]; addl=['#define '+x for x in M if x not in alld and x not in NOM]+pre+['#include "%s"'%x for x in I]+[x for x in addl if x not in pre]
        res['base']=[c for c,_ in drop.values()]
    if moremac:
        alld=set(re.findall(r'#\s*define\s+(\w+)',t)); mm=[x for x in moremac if x not in alld]; i=re.search(r'^[ \t]*#[ \t]*(include|define|pragma)\b',t,re.M); i=i.start() if i else 0
        if mm: ed.append((i,i,''.join('#define %s\n'%x for x in mm))); notes.append('macros of the base header')
    # in front of a template<> or comment line it does not matter; behind the includes above it does
    if addl: ed.append((pos,pos,'\n'.join(addl)+'\n'))
    ed.sort(key=lambda x:(x[0],x[1]),reverse=True); new=raw
    lastp=len(raw)+1
    for a,b,s in ed:
        if b>lastp: raise Hand('edits overlap %r'%[(x,y,z[:60],raw[x:y][:60]) for x,y,z in ed if x<b+5 and y>a-5][:4])
        new=new[:a]+s+new[b:]; lastp=a
    if 'pragafter' in OPT[o]:                                  # the shared def headers' own deleting destructor (0x0042D9A0) is not a size build in retail
        m=re.search(r'(?m)^#pragma optimize\("s",\s*on\)[^\n]*\n',new); inc=[x for x in re.finditer(r'(?m)^#\s*include[^\n]*\n',new)]
        if m and inc and inc[-1].start()>m.start() and not re.search(r'(?m)^(?:class|struct)\b[^;\n]*\{',clean_(new[m.end():inc[-1].start()])): new=new[:m.start()]+new[m.end():inc[-1].end()]+m.group(0)+new[inc[-1].end():]
    for l in dto:
        i=new.rfind('namespace {\nvoid* MakeOne'); x_='%s::~%s() { }\n'%(l,l); new=new[:i]+x_+new[i:] if i>0 else new.rstrip('\n')+'\n'+x_
    new=re.sub(r'\n[ \t]*(\n[ \t]*){2,}','\n\n',new)
    lab=re.compile(r'(?m)^[ \t]*(?:public|private|protected):[ \t]*\n(?:[ \t]*\n)*(?=[ \t]*(?:public|private|protected):)'); 
    while lab.search(new): new=lab.sub('',new)
    new=re.sub(r'(?m)(\bpublic:)[ \t]*\n[ \t]*public:[ \t]*$',r'\1',new)
    new=re.sub(r'(?m)^(public|private|protected):[ \t]*\n(?:[ \t]*\n)*(?=[ \t]*\};)','',new)
    res.update(new=new,notes=notes); return res
if __name__=='__main__':
    by=C.defaultdict(list)
    for q in VQ: by[q['object']].append((q['table'],q['retail']))
    out={}; k=C.Counter(); kc=C.Counter(); kl=C.Counter()
    for o,ts in sorted(by.items()):
        try:
            if o not in SRC: raise Hand('no source found')
            w=[]
            for tab,a in ts:
                ad=REFS.get((tab,o)) or {int(x,16) for x in a.split()}
                if len(ad)!=1: raise Hand('the row has one table name for %d retail tables'%len(ad))
                w.append((tab,next(iter(ad))))
            try: r=plan(o,w)
            except Hand as e0:
                if len(w)<2: raise
                ok=[];left=[]
                for x in w:
                    try: plan(o,[x]); ok.append(x)
                    except Hand as e1: left.append((x[0],x[1],str(e1)))
                if not ok: raise
                try: r=plan(o,ok)
                except Hand: 
                    r=plan(o,ok[:1]); left+=[(x[0],x[1],str(e0)) for x in ok[1:]]
                r['left']=left
            st='auto' if not r.get('debt') else 'auto, member dtor'
        except Hand as e: r={'row':o,'why':str(e)}; st='hand: '+re.sub(r'[\w:]*\b(C|N|I|T)[A-Z]\w+(::\w+)*','X',str(e).split('(')[0])[:90]
        r['status']=st; out[o]=r; n_=len(ts)-len(r.get('left',())); k[st]+=1; kc[st]+=n_; kl[st]+=len(ts)-n_
    savepoly(); pickle.dump(out,open(ME+'plan.pkl','wb'))
    for a,b in k.most_common(60): print(b,kc[a],kl[a],a)
