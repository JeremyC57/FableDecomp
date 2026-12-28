"""gen8.py: the class of a stand-in gets the decided name and scope (namespace or outer class around its definition), and a declaration gets the decided parameter and return types. Proof: compile."""
from gen3 import *
import subprocess
_u={}
def und(L):
    L=[n for n in dict.fromkeys(L) if n not in _u]
    for i in range(0,len(L),400):
        o=subprocess.run(['llvm-undname']+L[i:i+400],capture_output=True,text=True).stdout.split('\n');k=None
        for l in o:
            if l in L:k=l
            elif k and l.strip():_u.setdefault(k,l.strip());k=None
def scope(t):
    if not t:return None
    if t[0][0]=='i':fn=t[0][1]
    elif t[0][1]=='?$':return None
    else:fn=t[0][1]
    s=[];i=1
    while i<len(t) and t[i]!=('c','@'):
        if t[i][0]!='i':return None
        s.append(t[i][1]);i+=1
    return fn,s
def splitp(s):
    o=[];d=0;b=''
    for c_ in s:
        if c_ in'(<[':d+=1
        if c_ in')>]':d-=1
        if c_==',' and d==0:o.append(b.strip());b=''
        else:b+=c_
    if b.strip():o.append(b.strip())
    return o
def proto(R):
    """decided name -> (access, static?, return type, [parameter types], const?)"""
    u=_u.get(R)
    if not u or '`' in u.split('(')[0] and 'anonymous' not in u:return None
    m=re.match(r'(?:(public|protected|private): )?(static |virtual )?(.*)$',u);acc=m[1];st=m[2];b=m[3]
    m=re.match(r'(.*?)\b(__thiscall|__fastcall|__cdecl|__stdcall) (.*)$',b)
    if not m:return None
    ret=m[1].strip();rest=m[3];d=0;i=None
    for k,c_ in enumerate(rest):
        if c_=='<':d+=1
        elif c_=='>':d-=1
        elif c_=='(' and d==0:i=k;break
    if i is None:return None
    j=rest.rindex(')');P=splitp(rest[i+1:j]);P=[] if P==['void'] else P
    if any('(' in p or '[' in p for p in P+[ret]) or '...' in P:return None
    return acc,st,m[2],ret,P,rest[j+1:].strip().startswith('const')
FW=re.compile(r'\b(class|struct|enum) ([\w:]+)(?![\w:<])')
def fwd(types,t):
    """forward declarations for the types that the text does not know"""
    o=[]
    for k,n in FW.findall(' '.join(types)):
        p=n.split('::')
        if re.search(r'\b(?:class|struct|enum)\s+%s\b'%p[-1],bare(t)) :continue
        if len(p)==1:o.append('%s %s;'%(k,n))
        elif len(p)==2 and re.match(r'N[A-Z]',p[0]):o.append('namespace %s { %s %s; }'%(p[0],k,p[1]))
        elif len(p)==2 and p[0]!='std' and k!='enum' and not re.search(r'\b(?:class|struct)\s+%s\b'%p[0],bare(t)) and '/%s.h"'%p[0] not in t:o.append('class %s { public: %s %s; };'%(p[0],k,p[1]))
        elif len(p)==3 and re.match(r'N[A-Z]',p[0]) and k!='enum' and not re.search(r'\b(?:class|struct)\s+%s\b'%p[1],bare(t)) and '/%s.h"'%p[1] not in t:o.append('namespace %s { class %s { public: %s %s; }; }'%(p[0],p[1],k,p[2]))
    return list(dict.fromkeys(o))
def addfwd(t,F):
    if not F:return t
    L=t.split('\n');k=max([i for i,l in enumerate(L) if re.match(r'\s*#\s*include',l)] or [next((i for i,l in enumerate(L) if not l.startswith('//')),0)-1])
    return '\n'.join(L[:k+1]+F+L[k+1:])
def blk(t,i):
    d=0
    for j in range(i,len(t)):
        if t[j]=='{':d+=1
        elif t[j]=='}':
            d-=1
            if d==0:return j
    return None
def wrap(t,T,outer):
    """class T at file scope goes into the scopes outer (innermost first)"""
    b=bare(t)
    if len(b)!=len(t):return None
    if any(re.search(r'\b(?:class|struct|namespace)\s+%s\b'%re.escape(o),b) and not re.match(r'N[A-Z]|std$',o) for o in outer):return None
    O=list(reversed(outer));pre='';post='';ns=all(re.match(r'N[A-Z]|std$',o) for o in O)
    for o in O:pre+='namespace %s { '%o if re.match(r'N[A-Z]|std$',o) else 'class %s { public: '%o
    for o in outer:post+=' }' if re.match(r'N[A-Z]|std$',o) else ' };'
    post+=' using %s::%s;'%('::'.join(O),T) if ns else ' typedef %s::%s %s;'%('::'.join(O),T,T);S=[];done=False
    for m in re.finditer(r'(?m)^[ \t]*((?:class|struct)\s+%s\b)([^;{(]*)([;{])'%T,b):
        if m[3]==';':S.append((m.start(1),m.end(3),False))
        else:
            j=blk(b,m.end(3)-1);k=b.find(';',j) if j else -1
            if j is None or k<0:return None
            S.append((m.start(1),k+1,True));done=True
    if not S or not ns and len(S)>1:return None
    for n,(i,j,d) in reversed(list(enumerate(S))):
        t=t[:i]+pre+t[i:j]+(post if n==0 else ' }'*len(O))+t[j:]
    return t
def style(q,t):
    """class CThing const & -> const CThing&; the class key goes where the text knows the type"""
    q=re.sub(r'\b(class|struct|enum) ([\w:]+)',lambda m:m[2],q);q=re.sub(r'^([\w:]+(?:<.*>)?(?: \w+)?) const\b',r'const \1',q);return re.sub(r' ([*&])',r'\1',q)
def names(s):
    m=re.search(r'([A-Za-z_]\w*)\s*(=.*)?$',s);return m and m[1] or ''
def redecl(t,fn,P):
    """declarations (and definitions) of fn get the types of P"""
    acc,st,cc,ret,ps,con=P;b=bare(t)
    if len(b)!=len(t):return None
    ed=[];n=0
    for m in re.finditer(r'(?m)(^[ \t]*|(?<=[{;}:])[ \t]*)((?:(?:virtual|static|inline|extern|FABLE_\w+|__declspec\(\w+\)|\w+:)\s+)*)([\w:<>,*& ]*?[\w*&>]\s*?)?([ *&]*)\b((?:\w+::)*)%s\s*\('%re.escape(fn),b):
        if re.search(r'\b(return|else|if|while|new)\b',m[0]) :continue
        d=0;j=None
        for k in range(m.end()-1,len(b)):
            if b[k]=='(':d+=1
            elif b[k]==')':
                d-=1
                if d==0:j=k;break
        if j is None:continue
        tl=re.match(r'\s*(const\b)?\s*(;|\{|:|$)',b[j+1:j+200])
        if not tl:continue
        old=splitp(t[m.end():j]);old=[] if old==['void'] else old
        if len(old)!=len(ps):return None
        if not m[3] and ret:continue
        new=[]
        for o,q in zip(old,ps):
            nm=names(o);base=re.sub(r'\b(const|class|struct|enum|unsigned|signed|long|int|short|char|void|float|double|bool|__int64)\b|[*&\s]','',o)
            nm=nm if base and nm and base!=nm and (base.endswith(nm)) or re.match(r'(?:const )?(?:unsigned )?(?:long|int|short|char|void|float|double|bool)\b[\s*&]*\w+$',o) and nm not in('long','int','short','char','void','float','double','bool','const','unsigned') else ''
            new.append(style(q,t)+(' ' if nm else '')+nm)
        r_=(style(ret,t)+' ') if ret else '';mid=re.search(r'\b(FABLE_\w+CALL|__fastcall|__stdcall|__cdecl)\b',m[0])
        ed.append((m.start()+len(m[1])+len(m[2]),j+1+len(re.match(r'(?:\s*const\b)?',b[j+1:])[0]),r_+(mid[1]+' ' if mid and mid[1] not in m[2] else '')+m[5]+fn+'('+', '.join(new)+')'+(' const' if con else '')))
    if not ed:return None
    for i,j,x in reversed(ed):t=t[:i]+x+t[j:]
    return addfwd(t,fwd([ret]+ps,t))
def one_fix(t,sn,R,own):
    """list of (what, text)"""
    x,y=scope(toks(sn)),scope(toks(R))
    if not x or not y or not x[1] and y[1]:return []
    o=[];w=[]
    if x[1] and y[1] and x[1]!=y[1]:
        s,q=x[1],y[1]
        if s[0]!=q[0]:
            if re.search(r'\b(?:class|struct)\s+%s\b'%q[0],bare(t)):return []
            t=re.sub(r'(?m)^(?!// Leaf:)(.*)$',lambda m:re.sub((r'(?<!["\w])%s(?!["\w])' if len(s[0])>2 else r'(?<!["\w/])%s(?!["\w])(?=[^/]*(?://|$))')%re.escape(s[0]),q[0],m[0]) if not re.match(r'\s*#\s*include',m[0]) else m[0],t);w.append('%s -> %s'%(s[0],q[0]))
        if s[1:]!=q[1:]:
            if s[1:]:return []
            t=wrap(t,q[0],q[1:])
            if not t:return []
            w.append('%s into %s'%(q[0],'::'.join(reversed(q[1:]))))
    if x[0]!=y[0] and x[0][0]!='?' and y[0][0]!='?':t=re.sub(r'\b%s\b(?=\s*\()'%re.escape(x[0]),y[0],t);w.append('%s -> %s'%(x[0],y[0]))
    if w:o.append((', '.join(w),t))
    P=proto(R);fn=y[0]
    if P:
        if fn=='?0':fn=y[1][0]
        if re.match(r'\w+$',fn):
            z=redecl(t,fn,P)
            if z and z!=t:o.append((', '.join(w+['%s with the decided types'%fn]),z))
            if z:
                # a pointer that becomes a reference and the other way round, a number that becomes an enum
                p0=proto(sn)
                if p0 and len(p0[4])==len(P[4]):
                    v=args(body(z,fn,p0[4],P[4]) if own else z,fn,p0[4],P[4])
                    if v and v!=z:o.append((', '.join(w+['%s with the decided types, arguments follow'%fn]),v))
                    if own:
                        v=bodycast(z,fn,p0[4],P[4])
                        if v and v!=z:o.append((', '.join(w+['%s with the decided types, the old type by a cast'%fn]),v))
    return o
def body(t,fn,a0,a1):
    """the function's own body: a pointer parameter that has become a reference"""
    b=bare(t)
    for m in re.finditer(r'\b%s\s*\(([^;{}]*)\)\s*(?:const\s*)?\{'%re.escape(fn),b):
        A=splitp(t[m.start(1):m.end(1)]);j=blk(b,m.end()-1)
        if j is None or len(A)!=len(a1):continue
        x=t[m.end():j]
        for d,p,q in zip(A,a0,a1):
            n=names(d)
            if not n:continue
            if p[-1:]=='*' and q[-1:]=='&':
                x=re.sub(r'\b%s->'%n,n+'.',x);x=re.sub(r'(?<![\w)\]] )(?<![\w)\]])\*%s\b'%n,n,x);x=re.sub(r'(?<![\w.>&])%s\b(?![\w.(\[])(?=\s*[,)]|\s*[=!]=)'%n,'&'+n,x)
            elif p[-1:]=='&' and q[-1:]=='*':x=re.sub(r'\b%s\.'%n,n+'->',x);x=re.sub(r'&%s\b'%n,n,x)
        t=t[:m.end()]+x+t[j:];break
    return t
def bodycast(t,fn,a0,a1):
    """the function's own body: a parameter that is handed on or compared keeps its old type by a cast"""
    b=bare(t)
    for m in re.finditer(r'\b%s\s*\(([^;{}]*)\)\s*(?:const\s*)?\{'%re.escape(fn),b):
        A=splitp(t[m.start(1):m.end(1)]);j=blk(b,m.end()-1)
        if j is None or len(A)!=len(a1):continue
        x=t[m.end():j]
        for d,p,q in zip(A,a0,a1):
            n=names(d)
            if not n or p==q:continue
            c_='('+style(p,t)+')';y=('&' if q[-1:]=='&' and p[-1:]=='*' else '')+n
            if p[-1:]=='&':continue
            x=re.sub(r'(?<![\w.>&*])%s\b(?=\s*(?:[,);]|[=!]=|[+\-/|]))'%n,lambda m:c_+y,x);x=re.sub(r'(?<![\w.>&*])%s->'%n,'(%s%s)->'%(c_,y),x)
        return t[:m.end()]+x+t[j:]
    return None
def args(t,fn,a0,a1):
    b=bare(t);ed=[]
    for m in re.finditer(r'(?:->|\.|::|[(=!,;{}&|]\s*|\breturn\s+)%s\s*\('%re.escape(fn),b):
        d=0;j=None
        for k in range(m.end()-1,len(b)):
            if b[k]=='(':d+=1
            elif b[k]==')':
                d-=1
                if d==0:j=k;break
        if j is None:continue
        A=splitp(t[m.end():j])
        if len(A)!=len(a1) or any(re.match(r'(?:const )?[\w:]+(?:<.*>)?(?: \w+)?[ *&]+\w+$',x) for x in A):continue
        if re.match(r'\s*(const\s*)?\{',b[j+1:]):continue
        n=[]
        for x,p,q in zip(A,a0,a1):
            pe,qe=p[-1:],q[-1:]
            if pe=='*' and qe=='&':x='*'+x if re.match(r'[\w.>()\-]+$',x) else '*(%s)'%x
            elif pe=='&' and qe=='*':x='&'+x
            elif q.startswith('enum ') and qe not in'*&' and not p.startswith('enum'):x='(%s)%s'%(q[5:],x if re.match(r'\w+$',x) else '(%s)'%x)
            elif p.startswith('enum ') and pe not in'*&' and not q.startswith('enum'):x='(%s)%s'%(q,x if re.match(r'\w+$',x) else '(%s)'%x)
            n.append(x)
        if n!=A:ed.append((m.end(),j,', '.join(n)))
    for i,j,x in reversed(ed):t=t[:i]+x+t[j:]
    return t
def round_(H,n):
    F=[f for f in H if '/src/' in f and Q.fa(f) and current(f)[0] is not None];R=run({Q.fa(f):current(f)[0] for f in F},FL={Q.fa(f):current(f)[2] for f in F},say='state');CD={};W={}
    for f in F:
        a=Q.fa(f);r=R.get(a)
        if not isinstance(r,dict) or r['own']=='DIFFERENT':continue
        w=[(r['ownname'],DEC[a],True)] if a in DEC and r['ownname'] and not good(a,r) else []
        w+=[(sn,DEC[x],False) for x,sn in misfit(r) if x in DEC]
        W[f]=[q for q in dict.fromkeys(w) if q[0][:1]=='?' and q[1][:1]=='?' and not diff(q[0],q[1])]
    und([z for w in W.values() for q in w for z in q[:2]])
    for f,w in W.items():
        a=Q.fa(f);t0=current(f)[0];C=[]
        def leaf(x):return re.sub(r'(?m)^// Leaf:[ \t]*\S+',lambda m:'// Leaf: '+DEC[a],x,count=1) if a in DEC and LEAF.search(x) else leafline(f,x)
        al=t0;nm=[]
        for sn,R_,own_ in w[:8]:
            z=one_fix(t0,sn,R_,own_)
            for o,x in z[-4:]:
                if x not in[c_[1] for c_ in C]:C.append((o,leaf(x)))
            z=one_fix(al,sn,R_,own_)
            z=[q for q in z if 'by a cast' not in q[0]]
            if z:al=z[-1][1];nm.append(z[-1][0])
        if len(nm)>1:C.insert(0,('; '.join(nm)[:240],leaf(al)))
        C=[c_ for c_ in C if c_[1]!=t0 and braces(c_[1])==0]
        if C:CD[f]=C[:9]
    pickle.dump(CD,open(BD+'cand8_%d.pkl'%n,'wb'));print('round',n,len(CD),'files',sum(map(len,CD.values())),'candidates',flush=True)
    return improve(CD,H,'scope and signature %d'%n,9) if __name__=='__main__' else CD
if __name__=='__main__':
    putsrc();H=how();LG={}
    for n in(1,2):
        LG[n]=dict(round_(H,n))
    pickle.dump(LG,open(BD+'log8.pkl','wb'));tally(H)
