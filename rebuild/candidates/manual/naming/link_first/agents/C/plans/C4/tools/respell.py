#!/usr/bin/env python3
"""respell.py: in-place source edits that give a used (or a row's own) function the name that stands. No new class model is made: the
edits work on declarations the row already carries.
  edit(text, X, N, self_) -> (new text, [ops]) or raises Hand(reason)
Ops: class / namespace / type renamed, struct <-> class key, access / const / static letter, virtual (calls become qualified), parameter
and return types (call sites get & * or a cast), method renamed, `Dtor()` -> destructor, free stand-in -> member, plain -> template free function."""
import re,sys
sys.dont_write_bytecode=True
sys.path.insert(0,__file__.rsplit('/',1)[0])
from decor import parse,piece
class Hand(Exception): pass
TOK=re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|^[ \t]*#[ \t]*include[^\n]*|\'(?:\\.|[^\'\\\n])*\'',re.S|re.M)
def split(t):
    """[(is_code, text)]"""
    r=[];i=0
    for m in TOK.finditer(t):
        if m.start()>i: r.append((True,t[i:m.start()]))
        r.append((False,m[0])); i=m.end()
    if i<len(t): r.append((True,t[i:]))
    return r
def blank(t): return ''.join(s if c else re.sub(r'[^\n]',' ',s) for c,s in split(t))
def sub(rx,rp,t,cnt=0):
    """re.sub on code only (matches found in the text with comments and strings blanked)"""
    b=blank(t); out=[];i=0;n=0
    for m in re.finditer(rx,b,re.M):
        if cnt and n>=cnt: break
        out.append(t[i:m.start()]); out.append(rp(m) if callable(rp) else m.expand(rp)); i=m.end(); n+=1
    return ''.join(out)+t[i:],n
def match(b,i,o='{',c='}'):
    d=0
    while i<len(b):
        if b[i]==o: d+=1
        elif b[i]==c:
            d-=1
            if not d: return i
        i+=1
    raise Hand('unbalanced')
def commas(s):
    r=[];d=0;c=''
    for ch in s:
        if ch in '(<[{': d+=1
        elif ch in ')>]}': d-=1
        if ch==',' and d==0: r.append(c.strip()); c=''
        else: c+=ch
    return r+[c.strip()] if c.strip() or r else []
def csplit(s):
    """like commas, for call arguments: < and > are operators there"""
    r=[];d=0;c=''
    for ch in s:
        if ch in '([{': d+=1
        elif ch in ')]}': d-=1
        if ch==',' and d==0: r.append(c.strip()); c=''
        else: c+=ch
    return r+[c.strip()] if c.strip() or r else []
def fix(t):
    while '>>' in t: t=t.replace('>>','> >')
    return t
CC=r'__(?:thiscall|fastcall|stdcall|cdecl)'
def und(s,D,mv=False):
    """parts of an undecorated name: dict(access, static, virtual, ret, path, fn, targs, args, const)"""
    u=D(s)
    if not u: raise Hand('name does not demangle')
    if mv: u=moved(u)
    m=re.match(r'(?:(public|private|protected): )?(static )?(virtual )?(.*)$',u); acc,st,vi,r=m.groups()
    k=re.search(r'(?:^|\s)'+CC+r' ',r)
    if not k: raise Hand('calling convention not read')
    ret=r[:k.start()].strip(); cc=k[0].strip(); r=r[k.end():]
    if '(*' in u or '::*' in u: raise Hand('function pointer in the signature')
    # name up to the parameter list
    d=0
    for i,ch in enumerate(r):
        if ch=='<' and not r[:i].endswith('operator') and not r[:i].endswith('operator<'): d+=1
        elif ch=='>' and not r[:i].endswith('operator') and not r[:i].endswith('operator-') and not r[:i].endswith('operator>'): d-=1
        elif ch=='(' and d==0 and not r[:i].endswith('operator'): break
    else: raise Hand('no parameter list')
    nm=r[:i]; e=r.rindex(')'); a=r[i+1:e]; co=r[e+1:].strip()=='const'
    parts=[];d=0;c=''
    j=0
    while j<len(nm):
        if nm[j] =='<' : d+=1
        elif nm[j]=='>': d-=1
        if d==0 and nm.startswith('::',j): parts.append(c); c=''; j+=2; continue
        c+=nm[j]; j+=1
    fn=c; ta=''; parts=[fix(p) for p in parts]
    g=re.match(r'(\w+)<(.*)>$',fn)
    if g: fn,ta=g[1],g[2]
    return dict(access=acc,static=bool(st),virtual=bool(vi),ret=fix(ret),cc=cc,path=parts,fn=fn,targs=fix(ta),args=[] if a in('void','') else [fix(x) for x in commas(a)],const=co)
NAMES=re.compile(r'\b(class|struct|union|enum) ((?:\w+::)*\w+)')
def classdef(b,K):
    """[(start of the head, position of {, position of })] of the definitions of K; K may be `name<args>`: the full specialisation"""
    r=[]
    if '<' in K:
        for m in re.finditer(r'\b(class|struct)\s+%s\s*(:[^;{}()]*)?\{'%re.escape(K),b): r.append((m.start(),m.end()-1,match(b,m.end()-1)))
        return r
    for m in re.finditer(r'\b(class|struct)\s+(?:__declspec\([^)]*\)\s*)?(?:\w+::)*%s\b(?!\s*<)\s*(:[^;{}()]*)?\{'%re.escape(K),b): r.append((m.start(),m.end()-1,match(b,m.end()-1)))
    return r
def rename(t,A,B,ops,force=False):
    b=blank(t)
    if not re.search(r'\b%s\b'%re.escape(A),b): raise Hand('%s is not in the row text (a shared header declares it)'%A)
    isty=bool(re.search(r'\b(class|struct|enum|typedef[^;{}]*)\s+%s\b'%re.escape(A),b))
    if classdef(b,B): raise Hand('the row has its own %s next to %s'%(B,A))
    if isty and re.search(r'#[ \t]*include[^\n]*[/_"]%s\.h'%re.escape(B),t): raise Hand('shared header of %s next to the stand-in %s'%(B,A))
    if not isty and re.search(r'\b%s\b'%re.escape(B),b): raise Hand('the row already uses %s next to %s'%(B,A))
    if isty and re.search(r'\b(?:typedef|enum)\b[^;]*\b%s\s*;'%re.escape(B),b): raise Hand('the row has a typedef %s next to %s'%(B,A))
    t,n=sub(r'\b%s\b'%re.escape(A),B,t); ops.append('rename %s -> %s (%d)'%(A,B,n)); return t
def setkey(t,K,key,ops):
    o='struct' if key=='class' else 'class'; b=blank(t)
    if not re.search(r'\b%s\s+(?:\w+::)*%s\b'%(o,re.escape(K)),b): return t
    def rp(m):
        tail=m[2] or ''
        if m[3] and tail.strip().startswith(':') and not re.search(r'\b(public|private|protected)\b',tail): tail=re.sub(r':\s*',': '+('public ' if key=='class' else 'private '),tail,1)
        return key+' '+m[1]+tail+('{ public:' if m[3] and key=='class' else '{ private:' if m[3] else '')
    t,n=sub(r'\b%s\s+((?:\w+::)*%s)\b(\s*:(?!:)[^;{}()]*(?=\{)|\s*(?=\{))?(\{)?'%(o,re.escape(K)),lambda m: rp({1:m[1],2:m[2],3:m[3]}) if m[3] else m[0].replace(o,key,1),t)
    ops.append('%s %s'%(key,K)); return t
def wrap(t,K,ns,ops):
    """definition and forward declarations of the global K go into namespace ns; a using declaration keeps the row's text"""
    b=blank(t); L=[(s,match(b,o)) for s,o,_ in classdef(b,K)]
    F=[m.span() for m in re.finditer(r'\b(?:class|struct)\s+%s\s*;'%re.escape(K),b)]
    if not L and not F: raise Hand('%s has no declaration in the row text'%K)
    ed=[]
    for s,e in L:
        e=b.index(';',e)+1; ed.append((s,e))
    ed+=F; ed.sort(); out='';i=0
    for j,(s,e) in enumerate(ed): out+=t[i:s]+'namespace %s { '%ns+t[s:e]+' }'+(' using %s::%s;'%(ns,K)); i=e
    ops.append('%s into namespace %s'%(K,ns)); return out+t[i:]
def unwrap(t,ns,ops):
    b=blank(t); n=0
    while True:
        m=re.search(r'\bnamespace\s+%s\s*\{'%re.escape(ns),b)
        if not m: break
        e=match(b,m.end()-1); t=t[:m.start()]+t[m.end():e]+t[e+1:]; b=blank(t); n+=1
    if not n: raise Hand('namespace %s is not in the row text'%ns)
    t,_=sub(r'\busing\s+%s\s*::\s*\w+\s*;'%re.escape(ns),'',t); t,_=sub(r'\b%s\s*::\s*'%re.escape(ns),'',t); t,_=sub(r'\busing\s+namespace\s+%s\s*;'%re.escape(ns),'',t); ops.append('namespace %s removed'%ns); return t
def typeedits(x,n,t,ops,isns):
    """names inside parameters and return type that differ while the shape of the types agrees"""
    pairs=[]
    for a,c in zip([x['ret']]+x['args'],[n['ret']]+n['args']):
        A,C=NAMES.findall(a),NAMES.findall(c); h=re.match(r'(?:class|struct) ([\w:]+)((?: const)?(?: ?[*&])*)$',a); g=re.match(r'(class|struct) ([\w:]+<.*>)((?: const)?(?: ?[*&])*)$',c)
        if h and g and h[2].replace(' const','').strip()[:1]==g[3].replace(' const','').strip()[:1]:
            if ('T',h[1]) not in [z[0] for z in pairs]: pairs.append((('T',h[1]),(g[1],g[2])))
            continue
        if NAMES.sub('@',a)==NAMES.sub('@',c):
            for p,q in zip(A,C):
                if p!=q and (p,q) not in pairs: pairs.append((p,q))
    for (k1,p),(k2,q) in pairs:
        if k1=='T':
            t=tmpltype(t,p,k2,q,ops,isns); TS.append((p,k2+' '+q)); continue
        if 'enum' in(k1,k2) and k1!=k2: raise Hand('type %s against enum %s'%(p,q))
        t=moveclass(t,p.split('::'),q.split('::'),ops,isns)
        if k1!=k2: t=setkey(t,q.split('::')[-1],k2,ops); MOVES.append((k1,q,k2,q))
    return t
TS=[]
def retyped(x):
    z=lambda a: next((re.sub(r'\b(?:class|struct) %s\b'%re.escape(p),lambda m:q,a) for p,q in TS if re.search(r'\b(?:class|struct) %s\b'%re.escape(p),a)),a)
    return dict(x,ret=z(x['ret']),args=[z(a) for a in x['args']])
def moveclass(t,p,q,ops,isns):
    if p==q: return t
    k=re.search(r'\b(class|struct|enum)\s+%s\b'%re.escape(p[-1]),blank(t)); r=moveclass_(t,p,q,ops,isns); k=k[1] if k else 'class'
    MOVES.append((k,'::'.join(p),k,'::'.join(q))); return r
def moveclass_(t,p,q,ops,isns):
    if p[-1]!=q[-1]: t=rename(t,p[-1],q[-1],ops)
    a,b=p[:-1],q[:-1]
    if a==b: return t
    if any('<' in z for z in a+b): raise Hand('template scope')
    if len(a)==1 and len(b)==1 and re.search(r'\bnamespace\s+%s\b'%re.escape(a[0]),blank(t)): return rename(t,a[0],b[0],ops) if not re.search(r'\b%s\b'%re.escape(b[0]),blank(t)) else (_ for _ in ()).throw(Hand('both namespaces %s and %s are in the row'%(a[0],b[0])))
    if len(a)==1 and not b: return unwrap(t,a[0],ops)
    if not a and len(b)==1:
        if isns(b[0]): return wrap(t,q[-1],b[0],ops)
    if b and not isns(b[-1]) and (len(b)==1 or len(b)==2 and isns(b[0])) and (not a or a==b[:-1]): return nest(t,q[-1],b,a,ops)
    raise Hand('scope %s -> %s'%('::'.join(a) or 'global','::'.join(b) or 'global'))
def nest(t,K,b_,a,ops):
    """the row's class K becomes Outer::K; its place in the text stays, a typedef keeps the short name"""
    O=b_[-1]; ns=b_[0] if len(b_)==2 else ''; b=blank(t); od=classdef(b,O)
    if re.search(r'#[ \t]*include[^\n]*[/_"]%s\.h'%re.escape(O),t): raise Hand('%s nested in %s, which a shared header defines'%(K,O))
    if re.search(r'\btypedef\b[^;]*\b%s\s*;'%re.escape(K),b): raise Hand('%s is a typedef'%K)
    D=[(s,b.index(';',match(b,o))+1,1) for s,o,_ in classdef(b,K)]; F=[m.span()+(0,) for m in re.finditer(r'\b(?:class|struct)\s+%s\s*;'%re.escape(K),b)]; A=sorted(D+F)
    if not A: raise Hand('%s has no declaration in the row text'%K)
    k=re.match(r'class|struct',t[A[0][0]:])[0]; open_='namespace %s { '%ns if ns and not a else ''; close_=' }' if open_ else ''; full='::'.join(b_ if not a else b_[-1:])
    if od and od[0][0]>A[0][0]:
        if len(A)!=1 or not D: raise Hand('%s is used before its outer class %s'%(K,O))
        s,e,_=A[0]; o=od[0][1]; oe=b.index(';',match(b,o))+1; g=t[s:e]; t=t[:s]+t[e:o+1]+' public: '+g+t[o+1:oe]+' typedef %s %s;'%('::'.join(b_[-1:]+[K]),K)+t[oe:]
        ops.append('%s into class %s'%(K,O)); return t
    out='';i=0;first=1
    for s,e,d in A:
        g=t[s:e]; pre=''
        if first:
            if od: pre=''
            else: pre='struct %s { %s %s; }; '%(O,k,K)
        g=re.sub(r'^(class|struct)(\s+(?:__declspec\([^)]*\)\s*)?)%s\b'%re.escape(K),lambda m:m[1]+m[2]+O+'::'+K,g,count=1) if d else ''
        out+=t[i:s]+open_+pre+g+close_+(' typedef %s::%s %s;'%(full,K,K) if first else ''); i=e; first=0
    t=out+t[i:]
    if od: o=od[0][1]; t=t[:o+1]+' public: %s %s;'%(k,K)+t[o+1:]
    ops.append('%s into class %s'%(K,O)); return t
def calls(b,F,skip):
    """call sites of F: (start of the name, open paren, close paren)"""
    r=[]
    for m in re.finditer(r'(?<![\w~])%s\s*\('%re.escape(F),b):
        if any(s<=m.start()<e for s,e in skip): continue
        c=match(b,m.end()-1,'(',')'); pre=b[:m.start()].rstrip()
        if not pre.endswith('::') and re.match(r'\s*(const\s*)?\{',b[c+1:]) : continue        # a body: another overload or an inline member
        w=re.search(r'(\w+|>)\s*[*&]*$',pre)
        if w and w[1] not in('return','else','do','throw','delete','case','and','or','not') and not pre.endswith('&&') and re.search(r'(\w|>)(\s+|\s*[*&]+\s*)$',b[:m.start()]) and not re.match(r'\d',w[1]) and re.match(r'\s*(const\s*)?(=\s*0\s*)?;',b[c+1:]) and not re.search(r'[=(,?:]\s*[\w\s]*[*&]*\s*$',pre.split(';')[-1].split('{')[-1].split('}')[-1]): continue   # `T F(...);`
        r.append((m.start(),m.end()-1,c))
    return r
def conv(arg,a,c):
    pa,pc=a.endswith('*'),c.endswith('*'); ra,rc=a.endswith('&'),c.endswith('&'); base=lambda z: re.sub(r'\bconst\b|[*&]$|\b(class|struct)\b|\s','',z)
    same=base(a)==base(c)
    if pa and rc:
        z=arg[1:].strip() if arg.startswith('&') else '*'+(arg if re.fullmatch(r'[\w.>-]+',arg) else '(%s)'%arg)
        return z if same else '*(%s*)%s'%(c[:-1].strip(),'(%s)'%arg)
    if ra and pc:
        z=arg[1:].strip() if arg.startswith('*') else '&'+(arg if re.fullmatch(r'[\w.>\[\]-]+',arg) else '(%s)'%arg)
        return z if same else '(%s)%s'%(c,z)
    if same: return arg
    if ra and rc: return '(%s)(%s)'%(c,arg)
    if (pa and pc) or not(pa or pc or ra or rc): return '(%s)(%s)'%(c,arg)
    if pc or pa: return '(%s)(%s)'%(c,arg)
    raise Hand('argument %s against %s'%(a,c))
def generic(n,isns):
    """template declaration of a free function from its instance: a parameter type equal to a template argument becomes that parameter"""
    ta=commas(n['targs']); ar=list(n['args']); rt=n['ret']; P=['_A%d'%i for i in range(len(ta))]
    for i,a in sorted(enumerate(ta),key=lambda z:-len(z[1])):
        f=lambda s: P[i] if s==a else re.sub(re.escape(a)+r'(?= const &$| &$| const$)',P[i],s)
        ar=[f(s) for s in ar]; rt=f(rt)
    return 'template <%s> %s %s %s(%s);'%(', '.join('class '+p for p in P),rt,n['cc'],n['fn'],', '.join(ar))
ALLOC=re.compile(r', (?:class|struct) std::allocator<')
def noalloc(s):
    """the type text without the allocator argument of the containers"""
    while True:
        m=ALLOC.search(s)
        if not m: return s
        i=m.end(); d=1
        while d: d+={'<':1,'>':-1}.get(s[i],0); i+=1
        s=s[:m.start()]+s[i:].lstrip() if s[i:].lstrip().startswith('>') else s[:m.start()]+s[i:]
DEF={'vector':'%0','list':'%0','_List_base':'%0','_Vector_base':'%0','deque':'%0','set':'%0','multiset':'%0','slist':'%0','map':'pair<const %0, %1>','multimap':'pair<const %0, %1>','_Rb_tree':'%1'}
def addalloc(t,name,ops):
    """the row's own one-short container template gets STLport's allocator parameter (with its default)"""
    b=blank(t); hit=[m for m in re.finditer(r'\btemplate\s*<([^<>]*)>\s*(?:inline\s+)?(class|struct)\s+%s\b\s*(?=[:{;])'%name,b)]
    if not hit: raise Hand('container template %s is not in the row text'%name)
    n=len(hit[0][1].split(','))
    if 'lloc' in hit[0][1]: raise Hand('%s has an allocator parameter here already'%name)
    ed=[]; first=True
    for m in hit:
        ps=[re.sub(r'=.*','',p).split()[-1] for p in m[1].split(',')]
        if ps[0] in('class','typename'): raise Hand('unnamed template parameters')
        dv=DEF[name]
        for i,p in enumerate(ps): dv=dv.replace('%%%d'%i,p)
        if '%' in dv: raise Hand('template parameters of %s'%name)
        ed.append((m.start(1),m.end(1),t[m.start(1):m.end(1)].rstrip()+', class _Alloc'+(' = allocator<%s%s> '%(dv,' ' if dv.endswith('>') else '') if first else ''))); 
        if first and not re.search(r'\bclass\s+allocator\b|\bstruct\s+allocator\b',b[:m.start()]): ed.append((m.start(),m.start(),'template <class _Tp> class allocator; '))
        first=False
    for m in re.finditer(r'\btemplate\s*<([^<>]*)>([^;{}()]*?)\b%s\s*<([^<>]*)>(\s*::)'%name,b):
        if len(m[3].split(','))==n: ed.append((m.start(1),m.end(1),t[m.start(1):m.end(1)]+', class _Alloc')); ed.append((m.start(3),m.end(3),t[m.start(3):m.end(3)]+', _Alloc'))
    for s0,e,z in sorted(ed,reverse=True): t=t[:s0]+z+t[e:]
    ops.append('allocator parameter on the row\'s %s'%name); return t
def allocs(x,n,t,ops):
    """adds the allocator parameter to every container template whose instances lack it in x"""
    a=' '.join(x['path']+[x['ret'],x['targs']]+x['args']); c=' '.join(n['path']+[n['ret'],n['targs']]+n['args'])
    if a.count('std::allocator<')>=c.count('std::allocator<'): return t,x
    for m in re.finditer(r'(?:std::)?\b(%s)<'%'|'.join(DEF),c):
        nm=m[1]
        if re.search(r'\b%s<'%nm,a):
            try: t=addalloc(t,nm,ops)
            except Hand as e:
                if 'already' not in str(e): raise
        elif nm not in('vector','list'): pass
    if not ops: return t,x
    # x as it reads now: N's text wherever the two agree without the allocators
    q=lambda p,r: r if NAMES.sub('@',p)==NAMES.sub('@',noalloc(r)) and p==noalloc(r) else p
    return t,dict(x,path=[q(p,r) for p,r in zip(x['path'],n['path'])] if len(x['path'])==len(n['path']) else x['path'],ret=q(x['ret'],n['ret']),targs=q(x['targs'],n['targs']),args=[q(p,r) for p,r in zip(x['args'],n['args'])] if len(x['args'])==len(n['args']) else x['args'])
TA={'pair':('struct',2),'less':('struct',1),'greater':('struct',1),'_Select1st':('struct',1),'_Identity':('struct',1),'allocator':('class',1),'vector':('class',2),'list':('class',2),'_List_base':('class',2),'_Rb_tree':('class',5),'map':('class',4),'set':('class',3),
    'CCountedPointer':('class',1),'CIVCountedPointer':('class',1),'CKeyPairCompareLess':('class',2),'CArray':('class',1),'CDefPointer':('class',1),'CIntelligentPointer':('class',1),'CVectorMap':('class',3)}
def fwd(full,t,pos,isns,skip='',behind=''):
    """forward declarations of the classes a type text names and the row text before pos does not know: (global ones, those of namespace std)"""
    b=blank(t); decl=[]; std=[]; seen=set(); inc=re.search(r'#[ \t]*include[ \t]*["<][^">\n]*(stlport|engine/|vector|map|list|fable_)',t[:pos])
    for m in re.finditer(r'\b(class|struct|union|enum) ((?:\w+::)*(\w+))(<)?',full):
        k,q,w,tm=m.groups(); p=q.split('::')
        if q in seen or w==skip: continue
        seen.add(q); known=re.search(r'\b(class|struct|enum|union)\s+%s\b'%re.escape(w),b[:pos])
        if tm:
            if known or (p[0]=='std' and inc): continue
            if w not in TA:
                raise Hand('template %s is not known here'%q)
            z='template <%s> %s %s;'%(', '.join(['class']*TA[w][1]),k,w)
            if p[0]=='std': std.append(z)
            elif len(p)==1:
                if re.search(r'engine/%s\.h'%w,t): raise Hand('%s comes from a header behind the use'%w)
                decl.append(z)
            else: raise Hand('template %s'%q)
            continue
        if p[0]=='std':
            if not known and not inc: std.append('%s %s;'%(k,w))
            continue
        if k=='enum' and not known: raise Hand('enum %s is not declared before'%q)
        if any(not isns(z) for z in p[:-1]):
            if not re.search(r'\b(class|struct)\s+%s\b[^;{]*\{'%re.escape(p[-2]),b[:pos]):
                if re.search(r'\b(class|struct)\s+(%s|%s)\b'%(re.escape(p[-2]),re.escape(w)),b) or len(p)>3 or k=='enum': raise Hand('nested class %s'%q)
                decl.append(('namespace %s { '%p[0] if len(p)==3 else '')+'struct %s { %s %s; };'%(p[-2],k,w)+(' }' if len(p)==3 else ''))
            continue
        if known:
            if len(p)>1 and not re.search(r'\bnamespace\s+%s\b'%p[0],b[:pos]): raise Hand('%s is global in the row'%q)
            continue
        if behind and re.search(r'\b(class|struct)\s+%s\b[^;{]*\{'%re.escape(w),b) and len(p)==1: pass
        if len(p)>2: raise Hand('scope of %s'%q)
        decl.append(('namespace %s { '%p[0] if len(p)>1 else '')+'%s %s;'%(k,w)+(' }' if len(p)>1 else ''))
    return decl,std
def tmpltype(t,p,k,q,ops,isns):
    """the row's plain stand-in type p becomes the specialisation q (`std::pair<...>`): same body, old name a typedef"""
    i=q.index('<'); path=q[:i].split('::'); f=path[:-1]+[path[-1]+q[i:]]
    x=dict(path=p.split('::'),args=[],ret=''); n=dict(path=f,args=[k+' '+q],ret='')
    return specialise(t,x,n,ops,isns)[0]
def specialise(t,x,n,ops,isns):
    """the row's plain stand-in class becomes the full specialisation it stands for (same body), its old name a typedef"""
    C0=x['path'][-1]; full=n['path'][-1]; base=full[:full.index('<')]; ns='::'.join(n['path'][:-1])
    if len(n['path'])>2 or (ns and not isns(ns)): raise Hand('scope of the template class')
    b=blank(t)
    if re.search(r'\b(class|struct)\s+%s\b\s*(?!<)[^;<]*\{'%base,b): raise Hand('the row has its own %s next to %s'%(base,C0))
    haspri=bool(re.search(r'\b(class|struct)\s+%s\s*;'%base,b))
    if re.search(r'#[ \t]*include[ \t]*[<"](stlport/|engine/(CArray|CCountedPointer|CVectorMap)|vector|map|list|set)',t): raise Hand('the row includes a header that defines %s: use that type'%base)
    cd=classdef(b,C0)
    if len(cd)!=1: raise Hand('%d definitions of %s in the row text'%(len(cd),C0))
    if '%s@@Q'%'' in '' : pass
    s,o,e=cd[0]; end=b.index(';',e)+1
    if re.sub(r'\s','',b[e+1:end])!=';': raise Hand('declarator behind the class')
    # scope of the stand-in itself
    want=x['path'][:-1]
    if want and want!=n['path'][:-1]: raise Hand('stand-in inside %s'%'::'.join(want))
    ta=commas(full[full.index('<')+1:full.rindex('>')]); key=re.search(r'(class|struct) (?:\w+::)*%s<'%base,' '.join(n['args']+[n['ret']])); key=key[1] if key else 'struct' if base in('pair','less') else 'class'
    body=re.sub(r'\b%s\b'%re.escape(C0),base,t[o+1:e]); hd=t[s:o]; inh=re.search(r':(.*)$',hd,re.S); wask=hd.split()[0]
    decl,std=fwd(full,t,s,isns,skip=base,behind=C0)
    pri='template <%s> %s %s;'%(', '.join('class' if re.match(r'(class|struct|enum|unsigned|signed|bool|long|int|short|char|float|double|__int64)\b',a) else 'long' for a in ta),key,base)
    head=' '.join(decl)+(' namespace std { %s }'%' '.join(std) if std and ns!='std' else '')
    inner=(' '.join(std)+' ' if std and ns=='std' else '')+('' if haspri else pri)+' template <> %s %s%s {%s%s};'%(key,full,(' :'+inh[1].rstrip()) if inh else '',' public:' if key=='class' and wask=='struct' else ' private:' if key=='struct' and wask=='class' else '',body)
    tdns=want and '::'.join(want)==ns
    if tdns: new=inner+' typedef %s %s;'%(full,C0); 
    else: new=('namespace %s { %s }'%(ns,inner) if ns else inner)+' typedef %s%s %s;'%(ns+'::' if ns else '',full,C0)
    if tdns and head.strip():
        h=[m for m in re.finditer(r'\bnamespace\s+%s\s*\{'%re.escape(ns),b[:s]) if match(b,m.end()-1)>e]
        if len(h)!=1: raise Hand('declarations before namespace %s'%ns)
        t=t[:h[0].start()]+head+'\n'+t[h[0].start():s]+new+t[end:]; ops.append('%s is the specialisation %s'%(C0,full[:80])); MOVES.append(('class','::'.join(x['path']),key,'::'.join(n['path']))); return t,full
    t=t[:s]+(head+' ' if head.strip() else '')+new+t[end:]
    ops.append('%s is the specialisation %s'%(C0,full[:80])); MOVES.append(('class','::'.join(x['path']),key,'::'.join(n['path']))); return t,full
def edit(t,X,N,self_,D,isns):
    ops=[]; del TS[:]; x,n=und(X,D,True),und(N,D); F,G=x['fn'],n['fn']
    fx,fn=('Y'==(parse(X) or {}).get('l')),('Y'==(parse(N) or {}).get('l'))
    t,x=allocs(x,n,t,ops); full=None
    if not fx and not fn and x['path'] and n['path'] and '<' in n['path'][-1] and not '<' in x['path'][-1]:
        t,full=specialise(t,x,n,ops,isns); base=full[:full.index('<')]; C0=x['path'][-1]
        z=lambda q: re.sub(r'\b(?:class|struct) (?:std::)?%s\b'%re.escape(C0),'class '+'::'.join(n['path']),q)
        f0=x['fn']; x=dict(x,path=n['path'],ret=z(x['ret']),args=[z(a) for a in x['args']],fn=base if f0==C0 else '~'+base if f0=='~'+C0 else f0)
        nf=re.sub(r'<.*>$','',n['fn']) if n['fn'].lstrip('~').startswith(base) else n['fn']; n=dict(n,fn=nf); F,G=x['fn'],nf
    elif x['path'] and n['path'] and ('<' in n['path'][-1])!=('<' in x['path'][-1]): raise Hand('template class against a plain class %s'%n['path'][-1][:60])
    elif any('<' in p for p in x['path']+n['path']) and x['path']!=n['path']:
        a,c='::'.join(x['path']),'::'.join(n['path'])
        if NAMES.sub('@',a)!=NAMES.sub('@',c) or re.sub(r'<.*','',x['path'][-1])!=re.sub(r'<.*','',n['path'][-1]) or x['path'][:-1]!=n['path'][:-1]: raise Hand('template class differs: %s against %s'%(x['path'][-1][:50],n['path'][-1][:50]))
        t=typeedits(dict(x,ret=a,args=[]),dict(n,ret=c,args=[]),t,ops,isns); x=dict(x,path=n['path'])
    if x['path'] and '<' in x['path'][-1]:
        for z in(x,n):
            g=re.match(r'(~?\w+)<.*>$',z['fn']); 
            if g: z['fn']=g[1]
        F,G=x['fn'],n['fn']
    if not fx and not fn: return member(t,X,N,x,n,self_,ops,isns)
    if fx and fn: return freefn(t,x,n,self_,ops,isns)
    if fx: return tomember(t,x,n,self_,ops,isns)
    raise Hand('member against a free function')
def decls(b,F,s,e):
    """declarations (`;`) of F inside [s,e): (start of the statement, start of the name, (, ), end)"""
    r=[]
    for m in re.finditer(r'(?<![\w~:>.])(?:~\s*)?%s\s*\('%re.escape(F.lstrip('~')) if not F.startswith('~') else r'~\s*%s\s*\('%re.escape(F[1:]),b[s:e]):
        a=s+m.start(); 
        if F[0]!='~' and b[a]=='~': continue
        o=s+m.end()-1; c=match(b,o,'(',')'); q=re.match(r'\s*(const)?\s*(;|=\s*0\s*;|\{)',b[c+1:])
        if not q: continue
        k=max(b.rfind(z,0,a) for z in ';{}')+1; k=max(k,*(k2.end() for k2 in re.finditer(r'\b(?:public|private|protected)\s*:',b[:a]))) if re.search(r'\b(?:public|private|protected)\s*:',b[:a]) else k
        k+=len(b[k:a])-len(b[k:a].lstrip()); pre=b[k:a]
        if re.search(r'\breturn\b|=|\?|,|\(',pre): continue
        if not pre.strip() and F!=G_CTOR.get('k') and F[0]!='~': continue
        r.append((k,a,o,c,c+1+q.end(),q[2],bool(q[1])))
    return r
G_CTOR={}
MOVES=[]        # (old key, old qualified name, new key, new qualified name) of the row's earlier edits
def reset(): del MOVES[:]
def moved(u):
    for k,p,k2,q in MOVES:
        u=re.sub(r'\b(class|struct|union|enum) %s\b(?!::|<)'%re.escape(p),lambda m: k2+' '+q,u); u=re.sub(r'(?<=[ ])%s::'%re.escape(p),lambda m:q+'::',u)
        a,b=p.split('::')[-1],q.split('::')[-1]
        if a!=b and '<' not in b: u=re.sub(r'(?<=::)(~?)%s(?=\()'%re.escape(a),lambda m:m[1]+b,u)
        elif a!=b: u=re.sub(r'(?<=::)(~?)%s(?=\()'%re.escape(a),lambda m:m[1]+b[:b.index('<')],u)
    return u

def dstr(n,virt,name=None):
    return '%s%s%s(%s)%s;'%('virtual ' if virt else '',(n['ret']+' ') if n['ret'] else '',name or n['fn'],', '.join(n['args']) or '',' const' if n['const'] else '')
KW=set('void bool char short int long float double unsigned signed const class struct enum __int64'.split())
def pname(z):
    z=re.sub(r'=.*$','',z).strip(); m=re.match(r'(.*?[\s*&>])\s*(\w+)$',z,re.S)
    return m[2] if m and m[2] not in KW and not re.fullmatch(r'(const|class|struct|enum|\s)*',m[1]) else ''
def member(t,X,N,x,n,self_,ops,isns):
    if x['static']!=n['static']: raise Hand('static letter differs')
    F,G=x['fn'],n['fn']; C0,K=x['path'][-1],n['path'][-1]; tp='<' in K
    t=moveclass(t,x['path'],n['path'],ops,isns)
    if 'deleting d' in G: n=dict(n,args=[],ret=''); G='~'+K; n['fn']=G
    if len(x['args'])!=len(n['args']): raise Hand('number of parameters differs')
    if F==C0: F=K
    if F=='~'+C0: F='~'+K
    t=typeedits(x,n,t,ops,isns); x=retyped(x)
    # x with the names that now stand
    x2=dict(x,args=[ (c if NAMES.sub('@',a)==NAMES.sub('@',c) else a) for a,c in zip(x['args'],n['args'])]); 
    if NAMES.sub('@',x['ret'])==NAMES.sub('@',n['ret']): x2['ret']=n['ret']
    chg=[i for i,(a,c) in enumerate(zip(x2['args'],n['args'])) if a!=c]
    need=chg or x2['ret']!=n['ret'] or x['access']!=n['access'] or x['const']!=n['const'] or x['virtual']!=n['virtual'] or F!=G
    b=blank(t); cd=classdef(b,K)
    if tp:
        if not cd: cd=[(m.start(),m.end()-1,match(b,m.end()-1)) for m in re.finditer(r'\b(class|struct)\s+%s\b\s*(:[^;{}()]*)?\{'%re.escape(K[:K.index('<')]),b)]; gen=bool(cd)
        else: gen=False
        K=K[:K.index('<')]
        if need and gen and (chg or x2['ret']!=n['ret']): raise Hand('parameter or return type inside the row\'s template %s'%K)
    if not need:
        if not ops and not MOVES: raise Hand('no difference that this tool knows')
        return t,ops
    if not cd: raise Hand('%s has no definition in the row text (a shared header declares it)'%K)
    G_CTOR['k']=K; L=[d for s,o,e in cd for d in decls(b,F,o,e)]; L=[d for d in L if len(csplit(b[d[2]+1:d[3]].replace('void','') if b[d[2]+1:d[3]].strip()=='void' else b[d[2]+1:d[3]]))==len(x['args'])]
    if len(L)>1: L=[d for d in L if d[6]==x['const']]
    if len(L)!=1: raise Hand('%d declarations of %s::%s in the row text'%(len(L),K,F))
    k,a,o,c,e,tail,_=L[0]; dt=G.startswith('~') and not F.startswith('~')
    if tail=='{' and not (dt and self_ is False and x['virtual'] and re.match(r'\s*\{\s*\}',b[c+1:])): raise Hand('%s::%s has a body in the class'%(K,F))
    dt=G.startswith('~') and not F.startswith('~')
    names=[pname(z) for z in csplit(b[o+1:c])]
    if dt and re.search(r'~\s*%s\s*\('%re.escape(K),b[cd[0][1]:cd[0][2]]): raise Hand('%s declares its destructor next to %s'%(K,F))
    if F!=G and not dt and re.search(r'\b%s\b'%re.escape(G),b): raise Hand('the row already uses %s next to %s'%(G,F))
    # keep the row's own parameter text where the type stays
    pt=csplit(t[o+1:c]) if n['args'] else []
    pt=[ (z if i not in chg else n['args'][i]+' '+names[i]) for i,z in enumerate(pt)]
    ret=t[k:a] if x2['ret']==n['ret'] and not dt else ((n['ret']+' ') if n['ret'] else '')
    virt=n['virtual']; ret=re.sub(r'\bvirtual\s+','',ret); w=x['access']!=n['access']
    nd='%s%s%s(%s)%s;'%('virtual ' if virt else '',ret,G,', '.join(pt),' const' if n['const'] else '')
    if tail and tail[0]=='=': nd=nd[:-1]+' = 0;'
    if w: nd='%s: %s %s:'%(n['access'],nd,'public')
    calls_=calls(b,F,[(k,e)]) ; t0=t; ed=[(k,e,nd)]
    defs=[]
    for s,o2,c2 in calls_:
        pre=b[:s].rstrip(); isdef=self_ and re.search(r'\b%s\s*::\s*$'%re.escape(K),b[:s]) and re.match(r'\s*(const)?\s*(:[^:]|\{)',b[c2+1:]) 
        ar=csplit(t[o2+1:c2]); 
        if ar==['void']: ar=[]
        if len(ar)!=len(x['args']): continue
        if not isdef and re.search(r'::\s*$',b[:s]) and re.match(r'\s*(const)?\s*\{',b[c2+1:]): continue      # the definition of another class's member of that name
        if isdef:
            al=''; na=[]
            for i,z in enumerate(ar):
                if i not in chg: na.append(z); continue
                v=pname(z)
                a0,c0=x2['args'][i],n['args'][i]
                if not v: na.append(c0); continue
                if a0.endswith('*') and c0.endswith('&'): na.append(c0+' '+v+'_'); al+=' %s %s = (%s)&%s_;'%(a0,v,a0,v)
                elif a0.endswith('&') and c0.endswith('*'): na.append(c0+' '+v+'_'); al+=' %s %s = (%s)*%s_;'%(a0,v,a0,v)
                elif a0.endswith('&') or c0.endswith('&'): raise Hand('parameter %s against %s of the definition'%(a0,c0))
                else: na.append(c0+' '+v)
            q=re.match(r'\s*(const)?\s*',b[c2+1:]); br=b.index('{',c2)
            if al: ed.append((br+1,br+1,al))
            ed.append((s,c2+1+q.end(),'%s(%s)%s\n'%(G,', '.join(na),' const' if n['const'] else '')))
            if x2['ret']!=n['ret'] or dt:
                st=max(b.rfind(z,0,s) for z in ';}')+1; st=max(st,0); h=re.search(r'([\w][\w\s*&:<>,]*?)\s*((?:\w+\s*::\s*)+)$',b[st:s])
                if not h: raise Hand('return type of the definition not read')
                ed.append((st+h.start(1),st+h.end(1)+0,n['ret'])) if not dt else ed.append((st+h.start(1),st+h.start(2),''))
            defs.append(s); continue
        if self_ and re.search(r'\b%s\s*::\s*$'%re.escape(K),b[:s]) and re.match(r'\s*(const)?\s*;',b[c2+1:]) and not re.search(r'(->|\.)\s*%s\s*::\s*$'%re.escape(K),b[:s]): pass
        if not dt: ar=[conv(z,x2['args'][i],n['args'][i]) if i in chg else z for i,z in enumerate(ar)]
        else: ar=[]
        q=re.search(r'(->|\.|::)\s*$',b[:s]); nm=G
        if (virt and not x['virtual']) or dt:
            if q and q[1]!='::': nm=K+'::'+G
            elif not q: nm='this->'+K+'::'+G if dt else K+'::'+G
        ed.append((s,c2+1,'%s(%s)'%(nm,', '.join(ar))))
    if self_ and not defs: raise Hand('the definition of %s::%s was not found'%(K,F))
    ed.sort(reverse=True)
    for i,(s,e2,z) in enumerate(ed): t=t[:s]+z+t[e2:]
    if F!=G and not dt: t,_=sub(r'(?<=&)(\s*%s\s*::\s*)%s\b'%(re.escape(K),re.escape(F)),lambda m:m[1]+G,t)
    ops.append('declaration: '+nd[:160]); return t,ops
def freefn(t,x,n,self_,ops,isns):
    if len(x['args'])!=len(n['args']): raise Hand('number of parameters differs')
    if self_ and n['targs'] and not x['targs']: return tmpldef(t,x,n,ops,isns)
    if x['targs']:
        y=dict(x,args=[x['targs']]+x['args']); m2=dict(n,args=[n['targs']]+n['args'])
        if x['fn']!=n['fn'] and re.sub(r'<.*','',x['fn'])!=n['fn']: raise Hand('another template function')
        if any(NAMES.sub('@',a)!=NAMES.sub('@',c) for a,c in zip([x['ret']]+y['args'],[n['ret']]+m2['args'])): raise Hand('template function: arguments differ in shape')
        t=typeedits(y,m2,t,ops,isns)
        if x['path']!=n['path']: raise Hand('template function in another namespace')
        if not ops and not MOVES: raise Hand('no difference that this tool knows')
        return t,ops
    t=typeedits(x,n,t,ops,isns); x=retyped(x); F,G=x['fn'],n['fn']; b=blank(t)
    xa=[(c if NAMES.sub('@',a)==NAMES.sub('@',c) else a) for a,c in zip(x['args'],n['args'])]; chg=[i for i,(a,c) in enumerate(zip(xa,n['args'])) if a!=c]
    L=[]
    for m in re.finditer(r'(?<![\w~:>.])%s\s*\('%re.escape(F),b):
        o=m.end()-1; c=match(b,o,'(',')'); q=re.match(r'\s*;',b[c+1:]); k=max(b.rfind(z,0,m.start()) for z in ';{}')+1; k=max([k]+[h.end() for h in re.finditer(r'^[ \t]*#[^\n]*\n',b[:m.start()],re.M)]); k+=len(b[k:m.start()])-len(b[k:m.start()].lstrip())
        if q and re.search(r'\w[\s*&]+(%s\s+)?$'%CC,b[k:m.start()]) and not re.search(r'\breturn\b|=',b[k:m.start()]): L.append((k,m.start(),o,c,c+1+q.end()))
    if self_: raise Hand('free function definition: rename by hand')
    if len(L)!=1: raise Hand('%d declarations of %s in the row text'%(len(L),F))
    k,a,o,c,e=L[0]; ns='::'.join(n['path']); 
    if any(not isns(p) for p in n['path']): raise Hand('scope of the function')
    if G!=F and not ns and re.search(r'\b%s\b'%re.escape(G),b): raise Hand('the row already uses %s'%G)
    d=generic(n,isns) if n['targs'] else '%s %s %s(%s);'%(n['ret'],n['cc'],G,', '.join(n['args']))
    dg,ds=fwd(' '.join(n['args']+[n['ret'],n['targs']]),t,k,isns)
    if ns=='std': d=' '.join(ds+[d])
    if ns: d='namespace %s { %s }'%(ns,d)
    if ds and ns!='std': d='namespace std { %s } '%' '.join(ds)+d
    d=' '.join(dg+[d]); ed=[(k,e,d)]
    for s,o2,c2 in calls(b,F,[(k,e)]):
        ar=csplit(t[o2+1:c2])
        if len(ar)!=len(n['args']): raise Hand('call with other arguments')
        ar=[conv(z,xa[i],n['args'][i]) if i in chg else z for i,z in enumerate(ar)]
        ed.append((s,c2+1,'%s%s%s(%s)'%(ns+'::' if ns else '',G,'<%s >'%n['targs'] if n['targs'] else '',', '.join(ar))))
    if len(ed)<2: raise Hand('no call of %s in the row text'%F)
    for s,e2,z in sorted(ed,reverse=True): t=t[:s]+z+t[e2:]
    ops.append('declaration: '+d[:160]); return t,ops
def tmpldef(t,x,n,ops,isns):
    """`void __fastcall Sort_X(E* a, E* b, S c) {` becomes the explicit specialisation `template <> void __fastcall std::sort<...>(...) {`; the primary is declared before it"""
    t=typeedits(x,n,t,ops,isns); x=retyped(x); F,G=x['fn'],n['fn']; b=blank(t); ns='::'.join(n['path'])
    if any(not isns(p) for p in n['path']): raise Hand('scope of the function')
    D=[]
    for m in re.finditer(r'(?:^|(?<=[;}\n]))[ \t]*((?:static\s+|inline\s+)*[\w:<>,]+[\w\s*&:<>,]*?)\s*__fastcall\s+%s\s*\('%re.escape(F),b):
        c=match(b,m.end()-1,'(',')'); q=re.match(r'\s*\{',b[c+1:])
        if q: D.append((m,c))
        elif re.match(r'\s*;',b[c+1:]): raise Hand('%s is declared before its definition'%F)
    if len(D)!=1: raise Hand('%d definitions of %s'%(len(D),F))
    m,c=D[0]
    if x['path'] and x['path'][-1]!=ns:
        w=[z for z in re.finditer(r'\bnamespace\s+%s\s*\{'%re.escape(x['path'][-1]),b) if z.start()<m.start()<match(b,z.end()-1)]
        if w: raise Hand('the definition stands inside namespace %s'%x['path'][-1])
    ar=csplit(t[m.end():c]); na=[]; al=''
    if len(ar)!=len(n['args']): raise Hand('parameters of the definition')
    for z,a0,c0 in zip(ar,x['args'],n['args']):
        v=pname(z)
        if a0==c0 or NAMES.sub('@',a0)==NAMES.sub('@',c0): na.append(c0+' '+v); continue
        if not v: na.append(c0); continue
        if a0.endswith('&')!=c0.endswith('&'): raise Hand('parameter %s against %s'%(a0,c0))
        na.append(c0+' '+v)
    d=generic(n,isns); dg,ds=fwd(' '.join(n['args']+[n['ret'],n['targs']]),t,m.start(1),isns); d=' '.join((ds if ns=='std' else [])+[d])
    if ns: d='namespace %s { %s }'%(ns,d)
    if ds and ns!='std': d='namespace std { %s } '%' '.join(ds)+d
    full='%s%s<%s >'%(ns+'::' if ns else '',G,n['targs']); head=' '.join(dg+[d])+'\ntemplate <> %s __fastcall %s(%s)'%(re.sub(r'^(class|struct) ','',n['ret']),full,', '.join(na))
    ed=[(m.start(1),c+1,head)]+[(s,o2,full) for s,o2,c2 in calls(b,F,[(m.start(1),c+1)])]
    for s,e2,z in sorted(ed,reverse=True): t=t[:s]+z+t[e2:]
    ops.append('explicit specialisation '+full[:120]); return t,ops
def tomember(t,x,n,self_,ops,isns):
    """`void __fastcall K_dtor(K*)` or `R __fastcall K_F(K*, int edx, ...)`: the member itself"""
    if self_: return tomember_def(t,x,n,ops,isns)
    if x['cc']!='__fastcall' or not x['args'] or not n['path']: raise Hand('free function without this')
    F,K=x['fn'],n['path'][-1]; b=blank(t); first=NAMES.findall(x['args'][0]); dt=n['fn'].startswith('~')
    if '<' in K: raise Hand('stand-in for the template class %s: shared header'%K[:60])
    if not first: raise Hand('this is a void pointer')
    have=first[0][1].split('::')
    if have!=n['path']: t=moveclass(t,have,n['path'],ops,isns); b=blank(t); F=F if F!=have[-1] else K
    rest=x['args'][1:]
    if len(rest)==len(n['args'])+1 and rest[0] in('int','void *','unsigned int','long','unsigned long'): off=2
    elif len(rest)==len(n['args']): off=1
    else: raise Hand('number of parameters differs')
    cd=classdef(b,K)
    L=[m for m in re.finditer(r'(?:extern\s+)?[\w:]+[\s*&]+__fastcall\s+%s\s*\([^;{}]*\)\s*;'%re.escape(F),b)]
    if len(L)!=1: raise Hand('%d declarations of %s in the row text'%(len(L),F))
    ed=[(L[0].start(),L[0].end(),'')]; nd=dstr(n,n['virtual'])
    if n['access']!='public': raise Hand('%s member called from outside'%n['access'])
    if cd:
        s,o,e=cd[0]; body=b[o+1:e]
        if re.search(r'~\s*%s\s*\('%re.escape(K),body) and dt: nd=''
        v=re.search(r'\bvoid\s*\*\s*(\w*(?:vft|vtable|vftable|vptr|vtbl)\w*)\s*;',body,re.I)
        if n['virtual'] and v:
            if len(re.findall(r'\b%s\b'%re.escape(v[1]),b))>1: raise Hand('the row reads its explicit vtable member')
            ed.append((o+1+v.start(),o+1+v.end(),nd)); nd=''
        elif n['virtual'] and nd and not re.search(r'\bvirtual\b',body): raise Hand('%s has no virtual function and no vtable member in the row text'%K)
        if nd: ed.append((o+1,o+1,' public: '+nd))
    else:
        f=re.search(r'\b(class|struct)\s+%s\s*;'%re.escape(K),b)
        if not f: raise Hand('%s has no declaration in the row text'%K)
        ed.append((f.start(),f.end(),'class %s { public: %s };'%(K,nd))); ops.append('NEW small model of '+K)
    for s,o2,c2 in calls(b,F,[(L[0].start(),L[0].end())]):
        ar=csplit(t[o2+1:c2]); p=ar[0]; p=p if re.fullmatch(r'\w+',p) else '(%s)'%p
        ar=[conv(z,x['args'][i+off],n['args'][i]) for i,z in enumerate(ar[off:])]
        ed.append((s,c2+1,'%s->%s%s(%s)'%(p,K+'::' if n['virtual'] or dt else '',n['fn'],', '.join(ar))))
    for s,e2,z in sorted(ed,reverse=True): t=t[:s]+z+t[e2:]
    ops.append('member call: '+dstr(n,n['virtual'])[:140]); return t,ops

def tomember_def(t,x,n,ops,isns):
    """the definition `R __fastcall K_F(K* self, int edx, A a) {` becomes `R K::F(A a) { K* self=this;`"""
    if 'deleting d' in n['fn']: raise Hand('free stand-in definition: the member or its unit')
    F=x['fn']; b=blank(t)
    if x['cc']!='__fastcall' or not n['path']: raise Hand('free %s definition of a member'%x['cc'])
    K=n['path'][-1]
    if '<' in K: raise Hand('member of a template class')
    if x['args']:
        first=NAMES.findall(x['args'][0])
        if not first: raise Hand('this is a void pointer')
        have=first[0][1].split('::')
        if have!=n['path']: t=moveclass(t,have,n['path'],ops,isns)
    t=typeedits(dict(x,args=x['args'][-len(n['args']):] if n['args'] else []),n,t,ops,isns); x=retyped(x); b=blank(t)
    rest=x['args'][1:]; off=2 if len(rest)==len(n['args'])+1 else 1 if len(rest)==len(n['args']) else 0
    if not off: raise Hand('number of parameters differs')
    L=[m for m in re.finditer(r'(?:^|(?<=[;}\n]))[ \t]*((?:extern\s+)?[\w:<>,]+[\w\s*&:<>,]*?)\s*__fastcall\s+%s\s*\('%re.escape(F),b)]; DF=[];DC=[]
    for m in L:
        c=match(b,m.end()-1,'(',')'); q=re.match(r'\s*([;{])',b[c+1:])
        if q: (DF if q[1]=='{' else DC).append((m,c,c+1+q.end()))
    if len(DF)!=1: raise Hand('%d definitions of %s'%(len(DF),F))
    cd=classdef(b,K)
    if not cd: raise Hand('%s has no definition in the row text (a shared header declares it)'%K)
    m,c,e=DF[0]; ar=csplit(t[m.end():c]); sn=pname(ar[0]); xa=[(p if NAMES.sub('@',a)!=NAMES.sub('@',p) else p) for a,p in zip(x['args'][off:],n['args'])]; na=[]; al=''
    for z,a0,c0 in zip(ar[off:],x['args'][off:],n['args']):
        v=pname(z)
        if NAMES.sub('@',a0)==NAMES.sub('@',c0): na.append(z); continue
        if not v: na.append(c0); continue
        if a0.endswith('*') and c0.endswith('&'): na.append(c0+' '+v+'_'); al+=' %s %s = (%s)&%s_;'%(a0,v,a0,v)
        elif a0.endswith('&') or c0.endswith('&'): raise Hand('parameter %s against %s'%(a0,c0))
        else: na.append(c0+' '+v)
    st=re.sub(r'\s*[*]\s*$','',re.sub(r'\b%s\s*$'%re.escape(sn),'',ar[0]).strip()) if sn else ''
    body=t[e:]
    if sn: al=' %s* %s = this;'%(st.replace('const','').strip() if not n['const'] else 'const '+st.replace('const','').strip(),sn)+al
    cn=' const' if n['const'] else ''
    t2=t[:m.start(1)]+(n['ret']+' ' if n['ret'] else '')+'%s::%s(%s)%s\n{%s'%(K,n['fn'],', '.join(na),cn,al)+body
    for m2,c2,e2 in sorted(DC,key=lambda z:-z[0].start()):
        if m2.start()<m.start(): t2=t2[:m2.start(1)]+t2[e2:]
    nd=dstr(n,n['virtual']); b2=blank(t2); s,o,ee=classdef(b2,K)[0]; bd=b2[o+1:ee]
    if n['virtual'] and not re.search(r'\bvirtual\b',bd): raise Hand('%s has no virtual function in the row text'%K)
    if re.search(r'(?<![\w~])%s\s*\('%re.escape(n['fn']),bd): nd=''
    if nd: t2=t2[:o+1]+' %s: %s public: '%(n['access'],nd)+t2[o+1:]
    if calls(blank(t2),F,[]): raise Hand('the row calls itself')
    ops.append('member definition: '+dstr(n,n['virtual'])[:140]); return t2,ops

STDT=dict(TA,_List_iterator=('struct',2),_Nonconst_traits=('struct',1),_Const_traits=('struct',1),_Rb_tree_node=('struct',1),_Rb_tree_iterator=('struct',2))
def tidy(t0,t):
    """declarations that the edited text needs before its first use: class templates and allocator of namespace std, classes named with their namespace"""
    if re.search(r'#[ \t]*include[^\n]*(<vector>|<map>|<list>|<algorithm>|<utility>|<memory>|<functional>|<set>|stlport)',t): return t
    b=blank(t); add=[]
    for w,(k,n) in STDT.items():
        m=re.search(r'\bstd::%s\s*<'%w,b) or re.search(r'\btemplate\s*<>\s*(?:class|struct)\s+%s\s*<'%w,b)
        if not m: continue
        d=re.search(r'template\s*<\s*(?:class|typename)[^;{}<>]*(?:<[^<>]*>[^<>;{}]*)*>\s*(class|struct)\s+%s\b(?!\s*<)'%w,b)
        if d and d.start()<m.start(): continue
        add.append('template <%s> %s %s;'%(', '.join(['class']*n),d[1] if d else k,w))
    out='namespace std { %s }\n'%' '.join(add) if add else ''
    nw=[]
    for m in re.finditer(r'\b(class|struct) (N[A-Z]\w+)::(\w+)\b(?!\s*(?:<|::))',b):
        k,ns,w=m.groups()
        if (ns,w) in nw or any(re.search(r'\b(class|struct)\s+%s\s*[;{:]'%w,b[z.end():match(b,z.end()-1)]) for z in re.finditer(r'\bnamespace\s+%s\s*\{'%ns,b[:m.start()])): continue
        if re.search(r'\busing\s+namespace\s+%s\b'%ns,b) and re.search(r'\b(class|struct)\s+%s\b(?!::)'%w,b[:m.start()]): continue
        nw.append((ns,w)); out+='namespace %s { %s %s; }\n'%(ns,k,w)
    for ns,w,k in(('NParticleEngine','CParticleUpdateParameters','struct'),('NParticleEngine','CParticleUpdateParamDesc','class')):
        m=re.search(r'\b(class|struct) %s::%s\s*<'%(ns,w),b)
        if m and not re.search(r'template\s*<[^<>]+>\s*(class|struct)\s+%s\b'%w,b[:m.start()]): out+='namespace %s { template <class, class> %s %s; }\n'%(ns,m[1],w)
    if not out: return t
    i=0
    for m in re.finditer(r'^[ \t]*#[^\n]*\n',t,re.M):
        if re.match(r'[ \t]*#[ \t]*(include|pragma)',m[0]): i=m.end()
    if i and '{' in b[:i]:      # code between the includes: the declarations go before the first include that has code in front of it
        i=0
    if not i:
        m=re.search(r'\S',b); i=t.rfind('\n',0,m.start())+1 if m else 0
    return t[:i]+out+t[i:]

def edit_base(t,X,N,D,isns):
    """the row's class K keeps its name; the callee's declaration moves into a base class of the name N has:  struct Base { decl };  struct K : Base { ... }"""
    x,n=und(X,D,True),und(N,D)
    if x['static']: raise Hand('static')
    if not x['path'] or not n['path']: raise Hand('no class')
    K=x['path'][-1]; F=x['fn']; b=blank(t); L=classdef(b,K)
    if len(L)!=1: raise Hand('%s has no definition of its own here'%K)
    s,o,_=L[0]; c=match(b,o); body=b[o+1:c]
    m=[m for m in re.finditer(r'(?:^|(?<=[;{}:\n]))[ \t]*((?:virtual\s+)?[^;{}()\n]*?\b%s\s*\([^;{}]*\)\s*(?:const)?\s*;)[ \t]*(//[^\n]*)?'%re.escape(F),t[o+1:c])]
    if len(m)!=1: raise Hand('%d declarations of %s in %s'%(len(m),F,K))
    m=m[0]; d=m[1]; head=t[s:o]
    if d.startswith('virtual'): raise Hand('virtual callee')
    B='BaseOf_'+K; h=re.sub(r'\s*$','',head)
    h2=h+(' : public %s '%B if ':' not in blank(h).replace('::','') else '')
    if h2==h: h2=re.sub(r':(?!:)\s*',': public %s, '%B,h,1)
    t=t[:s]+'struct %s { %s };   %s\n'%(B,d.strip(),(m[2] or '').strip())+h2+' {'+t[o+1:o+1+m.start()]+t[o+1+m.end():]
    fake=X+'#base'; u=moved(D(X)); i=u.index(K+'::'); u=u[:i]+B+u[i+len(K):]
    return edit(t,fake,N,False,lambda q: u if q==fake else D(q),isns)
