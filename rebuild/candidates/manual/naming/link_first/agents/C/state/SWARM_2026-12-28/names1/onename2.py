"""onename2.py: the edits of onename.py that need templates: a local class becomes an explicit specialization of the real class template, a stand-in function becomes the real function template"""
import re,os,functools
from prove import W,INCRE,text
import onename as O
from onename import mask,close,classes,csub,cpp,decls,decls2,tsplit,ID,token,base,keys,cls_at,head0
import dem
@functools.lru_cache(None)
def htext(h):
    for p in(W+'rebuild/include/'+h,):
        if os.path.isfile(p): return p,text(p)
    return None,''
@functools.lru_cache(None)
def reach(h):
    S={h}; st=[h]; o=[]
    while st:
        x=st.pop(); p,t=htext(x)
        if not p: continue
        o.append(mask(t))
        for i in INCRE.findall(t)+re.findall(r'(?m)^[ \t]*#[ \t]*include[ \t]*<([^>]+)>',t):
            for c in(os.path.normpath(os.path.dirname(x)+'/'+i),i):
                if c not in S and os.path.isfile(W+'rebuild/include/'+c): S.add(c); st.append(c); break
    return '\n'.join(o)
def index(m):
    """(classes named, classes and enums named, classes with a body, specializations with a body, functions, variables, all words) of a masked text"""
    d={z for z in re.findall(r'\b(?:class|struct)\s+(\w+)',m)}; e=d|set(re.findall(r'\benum\s+(\w+)',m))
    b=set(re.findall(r'\b(?:class|struct)\s+(\w+)\s*(?:<[^;{}()]*>)?\s*(?::[^:;{}()][^;{}()]*)?\{',m)); s=set(re.findall(r'template\s*<\s*>\s*(?:class|struct)\s+(\w+)\s*<[^;{}()]*\{',m))
    return d,e,b,s,set(re.findall(r'(\w+)\s*\(',m)),set(re.findall(r'(\w+)\s*[;\[]',m)),set(re.findall(r'\w+',m))
@functools.lru_cache(None)
def index1(h): return index(mask(htext(h)[1]))
@functools.lru_cache(None)
def files(h):
    S={h}; st=[h]
    while st:
        x=st.pop(); p,t=htext(x)
        if not p: continue
        for i in INCRE.findall(t)+re.findall(r'(?m)^[ \t]*#[ \t]*include[ \t]*<([^>]+)>',t):
            for c in(os.path.normpath(os.path.dirname(x)+'/'+i),i):
                if c not in S and os.path.isfile(W+'rebuild/include/'+c): S.add(c); st.append(c); break
    return S
@functools.lru_cache(None)
def rindex(h): L=[index1(x) for x in files(h)]; return tuple(set().union(*[x[k] for x in L]) for k in range(7))
class Closure:
    def __init__(s,t): s.L=[index(mask(t))]+[rindex(h) for h in INCRE.findall(t) if '/src/compiled/' not in h]
    def q(s,k,b): return any(b in x[k] for x in s.L)
    def decl(s,b): return s.q(0,b)
    def decle(s,b): return s.q(1,b)
    def body(s,b): return s.q(2,b)
    def spec(s,b): return s.q(3,b)
    def func(s,b): return s.q(4,b.lstrip('~'))
    def var(s,b): return s.q(5,b)
    def word(s,b): return s.q(6,b)
def closure(t): return Closure(t)
def isns(x): return x=='std' or bool(re.match(r'N[A-Z0-9][A-Za-z0-9]*$',x)) and x not in('NULL',) or x.startswith('`')
def comps(name):
    """'std::vector<class X,..>' -> [(base, args or None)]"""
    o=[]
    for q in dem.quals(name):
        m=re.match(r'^([\w~`\' ]+?)<(.*)>$',q,re.S); o.append((m[1],dem.targs(m[2])) if m else (q,None))
    return o
def tparams(args):
    o=[]
    for i,a in enumerate(args): o.append('class T%d'%i if not re.fullmatch(r'-?\d+|true|false|0x[0-9a-fA-F]+',a) else 'int N%d'%i)
    return ', '.join(o)
def alltypes(ty):
    """every class or enum name (with key) in a demangled type, template arguments too: [(key, full name)]"""
    o=[]
    for m in re.finditer(r'\b(class|struct|enum|union) ',ty):
        i=m.end(); d=0; j=i
        while j<len(ty):
            c=ty[j]
            if c=='<': d+=1
            elif c=='>':
                if d==0: break
                d-=1
                if d==0 and ty[j+1:j+3]!='::': j+=1; break
            elif d==0 and c in ' ,*&()' : break
            j+=1
        o.append((m[1],ty[i:j]))
    return o
NEEDT={}; PEND=[]
def prim(t,b): return not re.search(r'template\s*<[^<>;{}()]*>\s*(class|struct)\s+%s\b'%b,mask(t))
def predecl(t,ty,skip=()):
    """declarations in front for what the type needs and the text (with its headers) does not have; None = cannot"""
    cl=closure(t); add=[]; inc=[]
    for k,n in alltypes(ty):
        C=comps(n); b,a=C[-1]; ns=[x for x,_ in C[:-1]]
        if n in skip: continue
        if '`' in n:
            if re.search(r'\b(class|struct|enum)\s+%s\b'%re.escape(b),mask(t)): continue
            return None
        if a is not None:
            if re.search(r'template\s*<[^<>;{}()]*>\s*(class|struct)\s+%s\b'%b,mask(t)) and ns==['std']: continue
            d='template <%s> %s %s;'%(tparams(a),k if k!='enum' else 'class',b)
        else:
            if NEEDT.get(n) and not [c for c in classes(t) if c[0]==ns[-1]]: PEND.append(n); continue
            if k=='enum' and (cl.decle(b) if not ns else re.search(r'namespace\s+%s\s*\{[^}]*\benum\s+%s\b'%(ns[-1],b),mask(t))) or not all(isns(x) for x in ns) and cl.decl(b) and cl.decl(ns[-1]): continue
            d='%s %s;'%(k,b) if k!='enum' else 'enum %s { };'%b
        if not all(isns(x) for x in ns):
            if [q for q in skip if q.split('::')[:len(ns)]==ns]: continue
            h=ns[0] if not isns(ns[0]) else '_'.join(ns[:2])
            f='engine/%s.h'%h
            if os.path.isfile(W+'rebuild/include/'+f) and re.search(r'\b(class|struct|enum)\s+%s\b'%b,mask(text(W+'rebuild/include/'+f))): inc.append('#include "%s"'%f); continue
            if any(os.path.isfile(W+'rebuild/include/%s/%s.h'%(p,h)) for p in('engine','libpk')): return None
            o='';e=''
            for x in ns: o+='namespace %s { '%x if isns(x) else 'class %s { public: '%x; e=(' }' if isns(x) else ' };')+e
            if len([x for x in ns if not isns(x)])>=1 and cl.decl([x for x in ns if not isns(x)][0]): return None
            d=o+d+e
        else:
            for x in reversed(ns): d='namespace %s { %s }'%(x,d)
        add.append(d)
    add=list(dict.fromkeys(add)); inc=list(dict.fromkeys(inc))
    return inc,add
def place(t,inc,add,before=None):
    m=mask(t); z=[x for x in re.finditer(r'(?m)^[ \t]*#[ \t]*(include|define|undef|pragma|endif)[^\n]*\n',m)]; c=[x[2] for x in classes(t)]; lim=min(c+[len(t)])
    dep=[0]
    for ch in m[:lim]: dep.append(dep[-1]+(ch=='{')-(ch=='}'))
    z=[x for x in z if x.start()<lim and dep[x.start()]==0]; i=z[-1].end() if z else head0(t); nl='\r\n' if '\r\n' in t else '\n'
    return t[:i]+''.join(x+nl for x in inc+add)+t[i:]
def rebrand(t,OLD,k,new):
    """the local class OLD gets the demangled name `new` (key k): namespace, template arguments"""
    C=comps(new); b,a=C[-1]; ns=[x for x,_ in C[:-1]]; D=[c for c in classes(t) if c[0]==OLD]
    if len(D)!=1 or '`' in new or any(x[1] for x in C[:-1]): return None
    n,k0,s,l,r=D[0]; full=cpp(new); m=mask(t); body=t[l:r+1]; head=t[s:l]; e=m.find(';',r)
    if m[r+1:e].strip() or cls_at(t,s): return None
    nest=[x for x in ns if not isns(x)]; ns=[x for x in ns if isns(x)]
    if nest:
        if a is not None or [isns(x) for x,_ in C[:-1]]!=sorted([isns(x) for x,_ in C[:-1]],reverse=True): return None
        h='_'.join(ns+[nest[0]]) if ns and ns!=['std'] else nest[0]
        if any(os.path.isfile(W+'rebuild/include/%s/%s.h'%(q,h)) for q in('engine','libpk')): return None
        kn=[c for c in classes(t) if c[0]==nest[0]]
        if kn or closure(t).body(nest[0]): return None
    p=predecl(t,k+' '+new,(new,)) 
    if p is None: return None
    inc,add=p
    if a is not None and not closure(t).decl(b):
        d='template <%s> %s %s;'%(tparams(a),k,b)
        for x in reversed(ns): d='namespace %s { %s }'%(x,d)
        add=add+[d]
    inner=cpp(b+('<'+', '.join(a)+'>' if a is not None else ''))
    body=csub(r'(?<![\w])(~?)%s(\s*\()'%OLD,lambda z:z[1]+b+z[2],body); body=csub(r'(?<!\w)%s(?!\w)(\s*>)?'%OLD,lambda z:full+(' >' if z[1] else ''),body)
    q=re.match(r'\s*(class|struct)\s+%s\s*(:.*)?$'%OLD,mask(head),re.S)
    if not q: return None
    inh=head[q.start(2):] if q[2] else ''
    if k=='class' and k0=='struct':
        if inh and not re.search(r'public|private|protected',inh): inh=inh.replace(':',': public',1)
        if not re.match(r'\{\s*public:',body): body='{ public:'+body[1:]
    new_='%s%s %s%s%s;'%('template <> ' if a is not None else '',k,inner,(' '+inh.rstrip()+' ') if inh else ' ',body)
    if nest:
        for_=''.join('class %s { public: '%x for x in nest)+k+' '+b+';'+' };'*len(nest)
        new_=for_+' '+new_.replace(k+' '+inner,k+' '+'::'.join(nest+[b]),1)
    if ns: new_=' '.join('namespace %s {'%x for x in ns)+' '+new_+' }'*len(ns)
    A,B=t[:s],t[e+1:]
    f=lambda x:csub(r'(?<!\w)%s\s*::\s*(~?)%s(?!\w)'%(OLD,OLD),lambda z:'\3'+z[1]+b,x)
    g=lambda x:csub(r'(?<![\w])(?:(class|struct)\s+)?%s(?!\w)(\s*;|\s*>)?'%OLD,lambda z:'' if z[1] and z[2] and z[2].strip()==';' else full+(' >' if z[2] and '>' in z[2] and full[-1]=='>' else z[2] or ''),x).replace('\3',full+'::')
    u=g(f(A))+new_+g(f(B)); return place(u,inc,add)
def calltemplate(t,on,o,n,own,cls=''):
    """a function gets the real function template's name: concrete types stay in the declaration, calls name the template arguments"""
    C=comps(n['q'][-1]); b,a=C[-1]; ns=n['q'][:-1]
    if a is None or not all(isns(x) and '`' not in x for x in ns) or not re.fullmatch(ID,b): return None
    d=decls(t,on,cls)
    if not d or cls: return None
    v=O.retype(t,O.CUR[0],O.CUR[1],'',on) if (o['args'],o['ret'])!=(n['args'],n['ret']) else t
    if v is None: return None
    ty=n['ret']+' '+' '.join(n['args']+a); p=predecl(v,ty)
    if p is None: return None
    d=sorted(decls(v,on,'')); m=mask(v); full='::'.join(ns+[b])+'<'+', '.join(cpp(x) for x in a)+' >'; sp=[]; inst=''
    for s,ns_,i,e,z in d:
        end=z if m[z-1]==';' else close(m,z-1,'{','}')+1; x=v[s:end]; k=ns_-s
        x=re.sub(r'^extern\s+("C"\s*)?|^static\s+|^inline\s+','',x); k-=len(v[s:end])-len(x); h=re.sub(r'template\s*<[^>]*>\s*$','',x[:k]) 
        if re.match(r'template\s*<',x): h=re.sub(r'^template\s*<[^>]*>\s*','',x[:k])
        y='template <%s> '%tparams(a)+h+b+x[k+len(on):]
        if m[z-1]!=';' and own: inst='template '+cpp(n['ret'])+' '+n['cc']+' '+full+'('+', '.join(cpp(w) for w in n['args'])+');'
        for q in reversed(ns): y='namespace %s { '%q+y+' }'
        sp.append((s,end,y))
    r='';q=0
    for s,e,y in sp: r+='\4'.join(['',''])[:0]+v[q:s]+'\4%d\4'%sp.index((s,e,y)); q=e
    r+=v[q:]; r=csub(r'(?<![\w.:>])%s\s*(<[^;(){}]*>)?\s*\('%on,lambda z:full+'(',r)
    for i,(s,e,y) in enumerate(sp): r=r.replace('\4%d\4'%i,y)
    if inst: r=r.rstrip()+'\n'+inst+'\n'
    return place(r,*p)
def headerhunk(t,cls,n):
    """-> (header path, new text, switch): engine/X.h gets the declaration of the member behind a switch that is off by default"""
    X='_'.join(n['q'][:-1]) if len(n['q'])<=2 or isns(n['q'][0]) else None
    if not X: return None
    p,h=htext('engine/%s.h'%X)
    if not p: return None
    c=[q for q in classes(h) if q[0]==n['q'][-2]]
    if len(c)!=1: return None
    b=base(n['q'][-1]); sw='FABLE_RETAIL_%s_%s'%(X.upper(),re.sub(r'\W','',b).upper()); 
    while closure(t).word(sw) or sw in h: sw+='_DECL'
    dc='%s%s %s(%s)%s;'%(n['st'],cpp(n['ret']),n['q'][-1],', '.join(cpp(w) for w in (n['args'] or [])),' const' if 'const' in n['const'] else ''); dc=dc.strip()
    if '<' in n['q'][-1] or '(' in ''.join(n['args'] or []): return None
    fw=[]
    for k,q in alltypes(n['ret']+' '+' '.join(n['args'] or [])):
        C=comps(q)
        if len(C)==1 and C[0][1] is None and k!='enum' and C[0][0]!=n['q'][-2]: fw.append('%s %s;'%(k,C[0][0]))
    pre='#ifdef %s\n%s\n#endif\n'%(sw,'\n'.join(dict.fromkeys(fw))) if fw else ''
    ls=h.rfind('\n',0,c[0][2])+1; hunk='\n#ifdef %s\n%s:\n    %s\n#endif\n'%(sw,n['acc'] or 'public',dc)
    x=h[:ls]+pre+h[ls:c[0][4]].rstrip()+hunk+h[c[0][4]:]
    return 'engine/%s.h'%X,x,sw
def more(t,old,new,selfsym,own):
    o,n=dem.split(old),dem.split(new); C=[]
    if not o or not n: return C
    if o['data'] or n['data']:
        oc,nc=o['q'][:-1],n['q'][:-1]
        if o['q'][-1]==n['q'][-1] and oc and nc and oc!=nc and oc[-1] in [c[0] for c in classes(t)]:
            v=rebrand(t,oc[-1],'class','::'.join(nc))
            if v: C.append(v)
            if re.fullmatch(ID,nc[-1]) and oc[-1]!=nc[-1] and len(nc)==1: C.append(token(t,oc[-1],nc[-1]))
        return C
    oc,nc=o['q'][:-1],n['q'][:-1]; on,nn=o['q'][-1],n['q'][-1]; O.CUR[:]=[old,new]
    dn=dem.dem(new); mem=lambda z:bool(z['acc'])
    # types first: aligned local classes of the signature
    A,B=[o['ret']]+(o['args'] or []),[n['ret']]+(n['args'] or [])
    u=t; ch=False
    if len(A)==len(B):
        for a,b in zip(A,B):
            if a==b: continue
            z=re.match(r'^(const )?(class|struct) (\w+)( const)?( ?[*&]| const)*$',a); y=[q for q in alltypes(b)][:1]
            if z and y and ('<' in y[0][1] or '::' in y[0][1]) and any(c[0]==z[3] for c in classes(u)) and y[0][1]!=z[3]:
                v=rebrand(u,z[3],y[0][0],y[0][1])
                if v: u=v; ch=True
    if ch: C.append(u)
    if mem(o) and mem(n) and nc:
        ocn=oc[-1]; full='::'.join(nc)
        if ('<' in nc[-1] or oc!=nc) and re.fullmatch(ID,ocn or '') and ocn in [c[0] for c in classes(t)]:
            k='struct' if any(k_=='struct' and q==full for k_,q in alltypes(' '.join([dn]+B))) else 'class'
            nf=re.sub(r'^.*?((?:%s).*)$'%re.escape(full.split('<')[0]),r'\1',full)
            v=rebrand(u if ch else t,ocn,k,full)
            if v:
                if re.fullmatch(ID,on) and re.fullmatch(ID,nn) and on!=nn and on!=ocn: v=token(v,on,nn)
                C.insert(0,v)
        # a class derived from the shared one only to add the member
        d=[c for c in classes(t) if c[0]==ocn]
    if not mem(o) and not mem(n) and '<' in nn and (re.fullmatch(ID,base(on))):
        v=calltemplate(u if ch else t,base(on),o,n,own)
        if v: C.insert(0,v)
    return C
