"""edit.py: writes the source edit for the uses of one object: candidates by recipe, each proven by the decorated names clang finds (ck.py).
 row(u, pairs) -> (new text, {X: recipe}, {X: reason})   pairs = [(X, target)]"""
import json,functools,hashlib
from kinds import *; import src, ck
sys.path.insert(0,W+'/tools/decomp_pipeline')
os.environ.setdefault('FABLE_ROOT',W); os.chdir(W)
import importlib
V=importlib.import_module('verify_and_land')
nh=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
TMP=ME+'/work/t'; os.makedirs(TMP,exist_ok=True)
NS_NAMES=set()
def names(txt,fl,tag='x'):
    p=TMP+'/%s_%d.cpp'%(tag,os.getpid()); open(p,'w',encoding='utf-8').write(txt)
    u,d,e=ck.run(p,fl)
    if u is None: return None,None,e
    return {nh(x) for x in u},{nh(x) for x in d},e
def asm(txt,fl,tag='x'):
    """optimised clang assembly of the text without labels' numbers: a proxy for 'the code did not change'"""
    p=TMP+'/%s_%d.cpp'%(tag,os.getpid()); open(p,'w',encoding='utf-8').write(txt); o=p[:-4]+'.s'
    cmd=['clang','--driver-mode=cl','--target=i686-pc-windows-msvc','-fms-compatibility-version=13.10.3077','/nologo','/w','/X','-Xclang','-ivfsoverlay','-Xclang',ME+'/work/cinc/ov.yaml','/I'+ME+'/work/hinc','/I'+W+'/rebuild/include','/I'+ck.INCV]+ck.flags_of(fl)+['/EHsc','/Zc:wchar_t-','/GS-','-Xclang','-std=c++98','-fdelayed-template-parsing','/c','/FA','/Fa'+o,'/Fo'+p[:-4]+'.o',p]
    import subprocess; r=subprocess.run(cmd,capture_output=True,text=True,cwd=W)
    if not os.path.exists(o): return None
    t=open(o,encoding='latin1').read(); os.unlink(o); return t
def funcs(s):
    """{function: body lines} of an assembly text"""
    out={}; cur=None
    for l in s.splitlines():
        m=re.match(r'^"?([?_@][^":]*)"?:',l)
        if m and not l.startswith('L'): cur=nh(m.group(1)); out[cur]=[]; continue
        if cur and l.strip() and not l.strip().startswith(('.','#','@')): out[cur].append(re.sub(r'\s*#.*','',nh(l.strip())))
    return out
# ---------- text helpers ----------
B=src.blank
def sub_ident(t,old,new):
    b=B(t); out=[]; i=0
    for m in re.finditer(r'(?<![\w])'+re.escape(old)+r'(?!\w)',b): out.append(t[i:m.start()]); out.append(new); i=m.end()
    return ''.join(out)+t[i:]
def stmt(t,q):
    """(start, end, has body) of the declaration that contains offset q"""
    b=B(t); i=q
    while i>0:
        c=b[i-1]
        if c in ';{}': break
        if c==':' and b[i-2:i-1]!=':' and b[i:i+1]!=':' and re.search(r'(public|private|protected)\s*$',b[:i-1]): break
        if c=='\n' and re.match(r'\s*#',b[b.rfind('\n',0,i-1)+1:i]): break
        i-=1
    d=0; j=q
    while j<len(b):
        c=b[j]
        if c=='(' : d+=1
        elif c==')': d-=1
        elif d==0 and c==';': return i,j+1,False
        elif d==0 and c=='{':
            k=1; j+=1
            while j<len(b) and k: k+={'{':1,'}':-1}.get(b[j],0); j+=1
            return i,j,True
        j+=1
    return None
def curacc(t,s,q):
    b=B(t)[s['body']:q]; lvl=0; acc='private' if s['kind']=='class' else 'public'
    for m in re.finditer(r'[{}]|\b(public|private|protected)\s*:',b):
        if m.group()=='{': lvl+=1
        elif m.group()=='}': lvl-=1
        elif lvl==0: acc=m.group(1)
    return acc
def cxx(ty,strip=()):
    t=re.sub(r'\b(class|struct|union|enum) ','',ty).replace("`anonymous namespace'::",'')
    while '>>' in t: t=t.replace('>>','> >')
    return t
def decl(sym,acc_now=None,elab=False):
    """C++ declaration of a decorated function name"""
    d=parse(sym); f=lambda x:cxx(x)
    name=d['comps'][-1]; cls=d['comps'][-2] if len(d['comps'])>1 else ''
    last=re.sub(r'<.*','',cls)
    ret=f(d['ret'])+' '
    if name.startswith('<ctor>'): name=last; ret=''
    elif name.startswith('<dtor>'): name='~'+last; ret=''
    elif name==cls or name=='~'+cls: name=name.replace(cls,last); ret=''
    elif d['name'].startswith(('<ctor>','<dtor>')): name=last; ret=''
    ps='' if d['params']==['void'] else ', '.join(f(p) for p in d['params'])
    conv={'__fastcall':'__fastcall ','__stdcall':'__stdcall ','__cdecl':''}.get(d['conv'],'') if d['st'] in('free','static','') and d['conv']!='__thiscall' else ''
    tm=''
    s=('static ' if d['st']=='static' else 'virtual ' if d['st']=='virtual' else '')+ret+conv+re.sub(r'<.*','',name) +'('+ps+')'+(' const' if d['this_cv']=='const' else '')+';'
    if '<' in name and not name.startswith('operator'):
        tm=tmpl(d)
        if not tm: return None
        return tm
    if acc_now and d['acc'] and d['acc']!=acc_now: s=d['acc']+': '+s+' '+acc_now+':'
    return s
def split_targs(s):
    """top level arguments of the last <...> of a component"""
    i=s.index('<'); s=s[i+1:s.rindex('>')]; out=[];d=0;c=''
    for ch in s:
        if ch in '<(': d+=1
        if ch in '>)': d-=1
        if ch==',' and d==0: out.append(c); c=''
        else: c+=ch
    return out+[c]
def tmpl(d):
    """declaration of a function template whose instance d is; the argument types are written with the parameters where they stand for one"""
    ta=split_targs(d['comps'][-1]); base=re.sub(r'<.*','',d['comps'][-1]); names=['T%d'%(k+1) for k in range(len(ta))]
    if any(a.startswith('&') for a in ta): return None
    num={k for k,a in enumerate(ta) if re.fullmatch(r'-?\d+',a)}
    order=sorted((k for k in range(len(ta)) if k not in num),key=lambda k:-len(ta[k]))
    def f(s):
        for k in order: s=re.sub(r'(?<![\w:])'+re.escape(ta[k])+r'(?!\w|::)','\x01%d\x02'%k,s)
        s=re.sub(r'\x01(\d+)\x02',lambda m:' '+names[int(m.group(1))]+' ',s)
        return re.sub(r' +',' ',cxx(s)).strip()
    conv={'__fastcall':'__fastcall ','__stdcall':'__stdcall '}.get(d['conv'],'')
    ps='' if d['params']==['void'] else ', '.join(f(q) for q in d['params'])
    s='template <%s> '%', '.join(('int ' if k in num else 'class ')+n for k,n in enumerate(names))+('static ' if d['st']=='static' else '')+f(d['ret'])+' '+conv+base+'('+ps+')'+(' const' if d['this_cv']=='const' else '')+';'
    return (d['acc']+': '+s) if d['acc'] else s
TK=re.compile(r"(?:(class|struct|union|enum) )?((?:[A-Za-z_]\w*|`anonymous namespace')(?:::(?:[A-Za-z_]\w*|`anonymous namespace'))*)|([^\w\s])|(\d+)")
def toks(s): return [m.groups() for m in TK.finditer(s)]
def sig(x):
    d=parse(x); return '|'.join([d['cls'],re.sub(r'^\w+(?=<)','',d['name']) if '<' in d['name'] and d['name'][0]!='<' else '',d['ret'],','.join(d['params'])])
def sigma(x,t):
    """type renames that turn the types of x into those of t, or None when the shapes differ"""
    a,b=toks(sig(x)),toks(sig(t))
    if len(a)!=len(b): return None
    r={}
    for p,q in zip(a,b):
        if p==q: continue
        if p[1] and q[1] and p[2:]==q[2:]:
            if r.setdefault((p[0] or '',p[1]),(q[0] or '',q[1]))!=(q[0] or '',q[1]): return None
        else: return None
    return r
BASICW={'int','long','short','char','bool','float','double','void','unsigned','signed','const'}
# ---------- header index ----------
@functools.lru_cache(None)
def hdridx():
    """class path -> headers under rebuild/include that define it"""
    p=ME+'/work/hdridx.json'
    if os.path.exists(p): return json.load(open(p))
    ix=collections.defaultdict(list); ns=set()
    for dp,_,fs in os.walk(W+'/rebuild/include'):
        for f in fs:
            if f.endswith(('.h','.hpp')):
                q=dp+'/'+f
                for s in src.sc(q):
                    if s['name']:
                        k='::'.join(x for x in s['path'] if x)
                        if s['kind']=='namespace': ns.add(k)
                        else: ix[k].append(os.path.relpath(q,W+'/rebuild/include'))
    d=dict(ix={k:sorted(set(v)) for k,v in ix.items()},ns=sorted(ns)); json.dump(d,open(p,'w')); return d
def insert_after_includes(t,line):
    b=B(t); ms=list(re.finditer(r'^[ \t]*#[ \t]*include[^\n]*\n',t,re.M))
    # not behind an include inside a conditional block or after the first definition of the row
    if ms:
        q=ms[-1].end(); return t[:q]+line+'\n'+t[q:]
    m=re.search(r'^(?!\s*//)(?!\s*$)[^\n]*',t,re.M); q=m.start() if m else 0
    return t[:q]+line+'\n'+t[q:]
def insert_before_top(t,q,line):
    if line.startswith('#include'): return t if line in t else insert_after_includes(t,line)
    return insert_before_top_(t,q,line)
def insert_before_top_(t,q,line):
    """line before the top level statement that contains offset q"""
    b=B(t); d=0; last=0
    ns=[(s['start'],s['body'],s['end']) for s in src.scopes(b) if s['kind']=='namespace']
    i=0; lvl=0; start=0
    for m in re.finditer(r'[{};]',b[:q]):
        c=m.group()
        if c=='{': lvl+=1
        elif c=='}':
            lvl-=1
            if lvl==0: start=m.end()
        elif lvl==0: start=m.end()
    # skip an own ';' and preprocessor lines / blank lines
    while True:
        m=re.match(r'\s*;|[ \t]*\n|[ \t]*#[^\n]*\n|[ \t]*[ ]*(?=\n)',b[start:q])
        if not m or not m.end(): break
        start+=m.end()
    ls=t.rfind('\n',0,start)+1
    if t[ls:start].strip()=='' : start=ls
    return t[:start]+line+'\n'+t[start:]
def fwd(path,key):
    """forward declaration of a class by its path; '' when an outer part is a class"""
    ps=path.split('::'); ns=set(hdridx()['ns'])
    out=''
    for i in range(len(ps)-1):
        if '::'.join(ps[:i+1]) not in ns and ps[i] not in ns: return ''
        out+='namespace %s { '%ps[i]
    return out+('%s %s;'%(key or 'class',ps[-1]))+' }'*(len(ps)-1)
# ---------- recipes: generators of (label, text) ----------
def find_member(t,cls,f):
    b=B(t); out=[]
    ss=src.scopes(b)
    for s in ss:
        if s['name']!=cls or s['kind']=='namespace': continue
        subs=[(x['body'],x['end']) for x in ss if x['start']>s['body'] and x['end']<=s['end']]
        rx=r'operator\s*'+re.escape(f[8:].strip()) if f.startswith('operator') else r'(?<![\w~])'+re.escape(f)
        for m in re.finditer(rx+r'\s*\(',b[s['body']:s['end']]):
            q=s['body']+m.start()
            if any(x<=q<y for x,y in subs): continue
            if b.count('{',s['body'],q)!=b.count('}',s['body'],q): continue
            out.append((s,q))
    return out
def simple(n): return re.sub(r'<.*','',n)
def mname(d):
    c=simple(d['comps'][-2]) if len(d['comps'])>1 else ''
    n=d['name']
    if n.startswith('<ctor>'): return c
    if n.startswith('<dtor>'): return '~'+c
    if n.startswith('operator'): return n
    return simple(n)
def r_dtor(t,x,g):
    d=parse(x); e=parse(g)
    if mname(d)[:1]!='~' or d['st'] not in('','virtual'): return
    for s,q in find_member(t,simple(d['comps'][-2]),mname(d)):
        st=stmt(t,q)
        if not st or st[2]: continue
        i,j,_=st; ls=t.rfind('\n',0,q)+1; le=t.find('\n',j); le=len(t) if le<0 else le
        if t[ls:j].strip()==t[i:j].strip() and not B(t)[j:le].strip(): yield 'dtor_implicit',t[:ls]+t[le+1:]
        else: yield 'dtor_implicit',t[:i]+' '+t[j:]
def r_drop(t,x,g):
    """the declaration in the derived / stand-in class goes, the base's is found"""
    d=parse(x)
    if d['st'] in('free','c') or mname(d)[:1]=='~': return
    for s,q in find_member(t,simple(d['comps'][-2]),mname(d)):
        if not s['bases']: continue
        st=stmt(t,q)
        if st and not st[2]: yield 'inherit',t[:st[0]]+t[st[1]:]
def key_change(t,name,k1,k2):
    b=B(t); out=[]; i=0; n=0
    for m in re.finditer(r'\b(struct|class)(\s+)'+re.escape(name)+r'\b(\s*(?::(?!:)([^{};]*))?\{)?',b):
        if m.group(1)!=k1: continue
        n+=1; out.append(t[i:m.start(1)]+k2+t[m.end(1):m.end(2)]+name)
        if m.group(3):
            h=t[m.end(2)+len(name):m.end()]
            if k2=='class':
                if m.group(4) and not re.search(r'\b(public|private|protected)\b',m.group(4)): h=re.sub(r':\s*',': public ',h,1)
                h+=' public:'
            elif not re.match(r'\s*(public|private|protected)\s*:',b[m.end():]): h+=' private:'
            out.append(h)
        else: out.append(t[m.end(2)+len(name):m.end()])
        i=m.end()
    return ''.join(out)+t[i:] if n else None
def r_types(t,x,g):
    s=sigma(x,g)
    if not s: return
    done=[]; u=t; lab=[]
    for (k1,n1),(k2,n2) in s.items():
        if n1 in BASICW or n2 in BASICW: return
        l1=n1.split('::')[-1]
        if n1==n2:
            v=key_change(u,l1,k1,k2)
            if v is None: return
            u=v; lab.append('type_key'); continue
        if n2 in BASICW or not re.search(r'\b'+l1+r'\b',B(u)): return
        if '::' in n1 and n1.split('::')[-1]==n2.split('::')[-1] and '::' not in n2: return
        l2=n2.split('::')[-1]; defined=[q for q in src.scopes(B(u)) if q['name']==l1 and q['kind']!='namespace']
        if '::' not in n1 and '::' not in n2:
            if re.search(r'\b(class|struct)\s+'+l2+r'\b[^;{]*\{',B(u)) and defined: return
            u=sub_ident(u,l1,l2); lab.append('type_name')
            if k1!=k2: u=key_change(u,l2,k1,k2) or u
        else: return
    yield '+'.join(sorted(set(lab))),u
def r_types_hdr(t,x,g):
    """a local stand-in goes, the shared header of the real class comes in"""
    s=sigma(x,g)
    if not s: return
    u=t; ix=hdridx()['ix']; h=[]
    for (k1,n1),(k2,n2) in s.items():
        if n1 in BASICW or n2 in BASICW: return
        l1=n1.split('::')[-1]
        c=[q for q in src.scopes(B(u)) if q['name']==l1 and q['kind']!='namespace']
        for q in sorted(c,key=lambda q:-q['start']):
            if B(u)[:q['start']].count('{')!=B(u)[:q['start']].count('}'): return
            e=B(u).find(';',q['end']); u=u[:q['start']]+u[e+1:]
        u=re.sub(r'^[ \t]*(class|struct)\s+'+l1+r'\s*;[^\n]*\n','',u,flags=re.M)
        if n1!=n2: u=sub_ident(u,l1,n2)
        cand=[p for p in ix.get(n2,[]) if p.startswith(('engine/','libpk/'))]
        if cand: h.append(sorted(cand,key=lambda p:(n2.split('::')[-1] not in p,len(p)))[0])
        else:
            f=fwd(n2,k2)
            if not f: return
            u=insert_after_includes(u,f)
    if not h: return
    for p in sorted(set(h)):
        if '"%s"'%p not in u: u=insert_after_includes(u,'#include "%s"'%p)
    yield 'type_header',u
HINC=ME+'/work/hinc'; HBJ=ME+'/work/hblocks.json'
_hb=[None]
def hblocks():
    if _hb[0] is None: _hb[0]=json.load(open(HBJ)) if os.path.exists(HBJ) else {}
    return _hb[0]
def hdr_text(h):
    """a shared header with the guarded declarations that this tool adds (nothing changes for a file that does not define the macro)"""
    t=open(W+'/rebuild/include/'+h,encoding='utf-8',errors='surrogateescape',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n'); L=[]
    def places(t):
        L=[]; b=B(t); SS=src.scopes(b)
        for mac,(h2,path,dl,acc,g) in hblocks().items():
            if h2!=h: continue
            for s in SS:
                if s['kind']!='namespace' and s['path']==path: L.append((b.rfind('}',s['body'],s['end']+1),'#ifdef %s\n%s:\n    %s\n#endif\n'%(mac,acc,dl)))
        return L
    L=places(t)
    if L:
        k0=t.rfind('\n',0,min(q for q,_ in L))+1          # asserts that move keep the number of their old line
        t=t[:k0]+re.sub(r'(?m)^([ \t]*)FABLE_STATIC_ASSERT\((?=[^\n]*\);)',lambda m:'%sFABLE_STATIC_ASSERT_AT(%d, '%(m.group(1),t.count('\n',0,k0+m.start())+1),t[k0:]); L=places(t)
    L=[(q,''.join(x for r,x in L if r==q)) for q in {r for r,_ in L}]
    for q,x in sorted(L,key=lambda z:-z[0]):
        k=t.rfind('\n',0,q)+1
        if t[k:q].strip(): t=t[:q]+'\n'+x+t[q:]
        else: t=t[:k]+x+t[k:]
    return t.replace('\n',nl)
def hadd(h,path,g):
    """declare the function g in the class path of header h under its own macro; returns the macro"""
    e=parse(g); HB=hblocks()
    for m,v in HB.items():
        if v[4]==g and v[0]==h: return m
    dl=re.sub(r'^(?:public|protected|private): ','',decl(g) or '')
    if not dl: return None
    ht=open(W+'/rebuild/include/'+h,encoding='utf-8',errors='replace').read()
    if not any(s['path']==path and s['kind']!='namespace' for s in src.scopes(B(ht.replace('\r\n','\n')))): return None
    base='FABLE_RETAIL_%s_%s'%('_'.join(simple(c) for c in path).upper(),re.sub(r'\W+','',{'operator=':'ASSIGN','operator==':'EQUAL','operator()':'CALL','operator[]':'INDEX'}.get(e['name'],('DTOR' if e['name'].startswith('<dtor') else 'CTOR' if e['name'].startswith('<ctor') else simple(e['name'])))).upper()); m=base+'_DECL'; k=1
    while m in HB or re.search(r'\b'+m+r'\b',ht): k+=1; m='%s_DECL%d'%(base,k)
    HB[m]=[h,path,dl,e['acc'] or 'public',g]
    f=HINC+'/'+h; os.makedirs(os.path.dirname(f),exist_ok=True); open(f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(hdr_text(h)); json.dump(HB,open(HBJ,'w'),indent=1)
    return m
def adddef(v,mac):
    m=re.search(r'(?m)^[ \t]*#[ \t]*include\b',v); l='#define %s\n'%mac
    if l in v: return v
    return v[:m.start()]+l+v[m.start():] if m else l+v
def hdr_of(key,p):
    """(header, class path) of the shared header that defines class key"""
    out=[h for h in hdridx()['ix'].get(key,[]) if h.startswith(('engine/','libpk/')) and '_quarantine' not in h]; l=key.split('::')[-1]
    return [(h,key.split('::')) for h in sorted(out,key=lambda h:(l+'.h' not in h,len(h)))[:1]]
def with_decl(v,key,p,g):
    """v with the declaration of g added to the shared header of its class"""
    for h,path in hdr_of(key,p):
        m=hadd(h,path,g)
        if not m: continue
        w=v if '"%s"'%h in v or any(q.endswith('/'+h) for q in src.closure(p)) else insert_after_includes(re.sub(r'(?m)^[ \t]*(class|struct)\s+'+path[-1]+r'\s*;[^\n]*\n','',v),'#include "%s"'%h)
        yield m,adddef(w,m)
def nested(n,k,p,known):
    """a class inside a class that nobody declares: the shared header that has it, else the outer class as a scope only"""
    ix=[h for h in hdridx()['ix'].get(n,[]) if h.startswith(('engine/','libpk/'))]
    ps=n.split('::'); ns=set(hdridx()['ns'])
    if ix: return '#include "%s"'%sorted(ix,key=lambda h:(ps[-2] not in h,len(h)))[0]
    if len(ps)<2 or re.search(r'\b(class|struct)\s+'+ps[-2]+r'\b',known) : return ''
    if not all('::'.join(ps[:i+1]) in ns for i in range(len(ps)-2)): return ''
    return ''.join('namespace %s { '%q for q in ps[:-2])+'class %s { public: %s %s; };'%(ps[-2],k or 'class',ps[-1])+' }'*(len(ps)-2)
def missing_fwds(t,p,g,q):
    """forward declarations for the types of g that the row and its headers do not declare"""
    known=B(t); clo=set()
    for h in src.incs(p): pass
    out=[]
    TT=toks(sig(g)); tm_={q[1] for q,r in zip(TT,TT[1:]) if q[0] and r[2]=='<'}
    for k,n,_,_ in TT:
        if not k or n in BASICW: continue
        if n in tm_ and n.startswith('std::'):
            l=n[5:]; rx=r'\b(class|struct)\s+'+l+r'\b'
            if '::' in l or re.search(rx,known) or any(re.search(rx,src.load(h)[1]) for h in src.closure(p)): continue
            S_=sig(g); i_=S_.index(n+'<')+len(n); dp=0; ar=1
            for ch in S_[i_:]:
                if ch=='<': dp+=1
                elif ch=='>': 
                    dp-=1
                    if dp==0: break
                elif ch==',' and dp==1: ar+=1
            f='namespace std { template <%s> %s %s; }'%(', '.join('class T%d'%(z+1) for z in range(ar)),k,l)
            if f not in out: out.append(f)
            continue
        if n in tm_:
            ix=[h for h in hdridx()['ix'].get(n,[]) if h.startswith(('engine/','libpk/'))]
            if re.search(r'\bclass\s+'+n.split('::')[-1]+r'\b',known): continue
            f='#include "%s"'%sorted(ix,key=lambda h:(n.split('::')[-1]+'.h' not in h,len(h)))[0] if ix else ''
            if not f: return None
            if f not in out: out.append(f)
            continue
        l=n.split('::')[-1]
        ns_=n.split('::')[:-1]
        if ns_:
            rx=r'\bnamespace\s+'+ns_[-1]+r'\s*\{[^{}]*\b(class|struct|enum|union)\s+'+l+r'\b'; path=n.split('::')
            has=lambda b,sc_: re.search(rx,b) or any(q['path'][-len(path):]==path for q in sc_)
            if has(known,src.scopes(known)) or any(has(src.load(h)[1],src.sc(h)) for h in src.closure(p)): continue
        else:
            if re.search(r'\b(class|struct|enum|union)\s+'+l+r'\b',known): continue
            if any(re.search(r'\b(class|struct|enum|union)\s+'+l+r'\b',src.load(h)[1]) for h in src.closure(p)): continue
        f=(fwd(n,k) or nested(n,k,p,known)) if k!='enum' else ('enum %s { %s_Force32 = 0x7fffffff };'%(n,n) if '::' not in n else '')
        if not f: return None
        if f not in out: out.append(f)
    return out
def redeclare(t,p,x,g):
    """same class or both free: the declaration is written from the right name, the calls take the new name"""
    d,e=parse(x),parse(g)
    if '<' in e['comps'][-1] and not e['name'].startswith('<'): return
    if e['name'].startswith(('<ctor>','`')) and not d['name'].startswith('<ctor>'): return
    if (d['st']=='free')!=(e['st']=='free'): return
    if d['st']!='free' and min(len(d['comps']),len(e['comps']))<2: return
    fx,fe=mname(d),mname(e)
    if d['st']=='free':
        b=B(t); L=[]
        for m in re.finditer(r'(?<![\w~.>:])'+re.escape(fx)+r'\s*\(',b):
            if b.count('{',0,m.start())-b.count('}',0,m.start())==sum(1 for s in src.scopes(b) if s['kind']=='namespace' and s['body']<=m.start()<s['end']): L.append((None,m.start()))
        if e['cls'] and e['cls']!=d['cls']: return
    else:
        if simple(d['comps'][-2])!=simple(e['comps'][-2]): return
        L=find_member(t,simple(d['comps'][-2]),fx)
    if len(L)>4: return
    for s,q in L:
        st=stmt(t,q)
        if not st: continue
        if st[2]: continue
        nd=decl(g,curacc(t,s,q) if s else None)
        if not nd: return
        i,j,_=st; lead=re.match(r'\s*',B(t)[i:j]).end()
        if re.search(r'\bextern\s*"C"',t[i:j]) : nd=nd
        u=t[:i+lead]+nd+t[j:]
        if fx!=fe:
            # rename the calls: everything outside the new declaration
            a,z=u[:i+lead],u[i+lead+len(nd):]
            u=sub_ident(a,fx,fe)+nd+sub_ident(z,fx,fe)
        ff=missing_fwds(u,p,g,i)
        if ff is None: ff=[]
        for f in ff: u=insert_before_top(u,i,f)
        yield 'redeclare'+('+name' if fx!=fe else ''),u
def r_class(t,p,x,g):
    """the used class is a stand-in for the class of the right name: rename it, or take the shared header"""
    d,e=parse(x),parse(g)
    if d['st'] in('free','c') or e['st'] in('free','c'): return
    if '<' in e['cls'] or '<' in d['cls']: return
    c1=d['cls'].split('::'); c2=e['cls'].split('::')
    if c1==c2: return
    ns=set(hdridx()['ns']); l1=c1[-1]
    defs=[q for q in src.scopes(B(t)) if q['name']==l1 and q['kind']!='namespace']
    base=t; fx,fe=mname(d),mname(e)
    if not defs: return
    if len(c2)==1 and len(c1)==1:
        if not re.search(r'\b(class|struct)\s+'+c2[0]+r'\b',B(t)):
            u=sub_ident(t,l1,c2[0]); yield 'class_name',u
            y=x.replace('@'+l1+'@@','@'+c2[0]+'@@',1) if x.startswith('?') else x
            if x.startswith('??'): y=re.sub(r'^(\?\?(?:_?[0-9A-Z]))'+l1+'@@',lambda m:m.group(1)+c2[0]+'@@',x)
            if y!=g:
                for lab,v in r_ctor(u,p,y,g): yield 'class_name+'+lab,v
                for lab,v in redeclare(u,p,y,g): yield 'class_name+'+lab,v
    if len(c2)>1 and all('::'.join(c2[:i+1]) in ns for i in range(len(c2)-1)) and len(c1)==1 and len(defs)==1 and not re.search(r'\bnamespace\b[^{]*\{[^}]*\b'+c2[-1]+r'\b',B(t)):
        q=defs[0]; en=B(t).find(';',q['end'])+1
        body=t[q['start']:en]; full=e['cls']
        nb=sub_ident(body,l1,c2[-1]); nb=' '.join('namespace %s {'%n for n in c2[:-1])+'\n'+nb+'\n'+'}'*(len(c2)-1)
        a=re.sub(r'(?m)^([ \t]*)(class|struct)\s+'+l1+r'\s*;',lambda m:m.group(1)+' '.join('namespace %s {'%n for n in c2[:-1])+' %s %s; '%(m.group(2),c2[-1])+'}'*(len(c2)-1),t[:q['start']])
        a=a if a==t[:q['start']] else a
        u=sub_ident(a,l1,full) if a==t[:q['start']] else a
        u=u+nb+sub_ident(t[en:],l1,full)
        yield 'class_namespace',u
        y=x.replace('@'+l1+'@@','@'+'@'.join(reversed(c2))+'@@',1)
        if x.startswith('??'): y=re.sub(r'^(\?\?(?:_?[0-9A-Z]))'+l1+'@@',lambda m:m.group(1)+'@'.join(reversed(c2))+'@@',x)
        if nh(y)!=nh(g):
            for lab,v in r_ctor(u,p,y,g): yield 'class_namespace+'+lab,v
            for lab,v in redeclare(u,p,y,g): yield 'class_namespace+'+lab,v
    # shared header in place of the stand-in
    ix=hdridx()['ix'].get(e['cls'],[]); cand=[h for h in ix if h.startswith(('engine/','libpk/'))]
    cand=sorted(cand,key=lambda h:(c2[-1] not in h,len(h)))[:2]
    for h in cand:
        u=t
        for q in sorted(defs,key=lambda q:-q['start']):
            if B(u)[:q['start']].count('{')!=B(u)[:q['start']].count('}'): break
            en=B(u).find(';',q['end']); u=u[:q['start']]+u[en+1:]
        else:
            u=re.sub(r'(?m)^[ \t]*(class|struct)\s+'+l1+r'\s*;[^\n]*\n','',u)
            u=sub_ident(u,l1,e['cls'])
            if fx!=fe: u=sub_ident(u,fx,fe)
            if '"%s"'%h not in u: u=insert_after_includes(u,'#include "%s"'%h)
            yield 'class_header',u
            isc=d['name']=='<ctor>'==e['name']
            if isc and d['params']!=e['params']:
                w=ctor_args(u,c2[-1],d,e)
                if w and w!=u: u=w; yield 'class_header+ctor',u
            m_=hadd(h,c2,g) if '`' not in e['cls'] else None
            if m_: yield 'class_header+decl:'+m_,adddef(u,m_)
def args(b,i):
    """argument spans of the call whose '(' stands at i; end offset"""
    d=0; a=[]; s=i+1
    for j in range(i,len(b)):
        c=b[j]
        if c in '([{': d+=1
        elif c in ')]}':
            d-=1
            if d==0:
                if b[s:j].strip(): a.append((s,j))
                return a,j+1
        elif c==',' and d==1: a.append((s,j)); s=j+1
    return None,None
def r_free2member(t,p,x,g):
    """free __fastcall stand-in f(this, ...) -> member call"""
    d,e=parse(x),parse(g)
    if d['st'] not in('free','c') or e['st'] in('free','c','static'): return
    if '<' in e['comps'][-1] and not e['name'].startswith('<'): return
    if e['name'].startswith(('<ctor>','`','operator')) or '<' in e['cls']: return
    f=mname(d) if d['st']=='free' else d['comps'][-1]
    b=B(t); L=[]
    nsp=[(s['body'],s['end']) for s in src.scopes(b) if s['kind']=='namespace']
    dep=lambda q:b.count('{',0,q)-b.count('}',0,q)-sum(1 for y,z in nsp if y<=q<z)
    decls=[];calls=[]
    for m in re.finditer(r'(?<![\w~.>:])'+re.escape(f)+r'\s*\(',b):
        (decls if dep(m.start())==0 else calls).append(m)
    if len(decls)!=1 or not calls: return
    st=stmt(t,decls[0].start())
    if not st or st[2]: return
    npar=0 if e['params']==['void'] else len(e['params'])
    full=e['cls']; last=simple(e['comps'][-2]); me=mname(e)
    u=t
    for m in reversed(calls):
        a,en=args(b,m.end()-1)
        if a is None or not a: return
        obj=t[a[0][0]:a[0][1]].strip(); rest=[t[y:z].strip() for y,z in a[1:]]
        if len(rest)==npar+1: rest=rest[1:]
        elif len(rest)!=npar: return
        ptr='((%s*)(%s))'%(full,obj)
        if re.fullmatch(r'this',obj) and False: ptr='this'
        call='%s->%s%s(%s)'%(ptr,(full+'::') if e['st']=='virtual' else '',me,', '.join(rest))
        u=u[:m.start()]+call+u[en:]
    i,j,_=st; lead=re.match(r'\s*',b[i:j]).end()
    cs=[q for q in src.scopes(B(t)) if q['name']==last and q['kind']!='namespace' and q['start']<i]
    dl=decl(g)
    if not dl: return
    ix=[h for h in hdridx()['ix'].get(full,[]) if h.startswith(('engine/','libpk/'))]
    if cs and all(q['name']==last for q in cs):
        q=cs[-1]; v=u[:i+lead]+u[j:]
        yield 'member_call_local',v[:q['body']]+' '+(decl(g,'private' if q['kind']=='class' else 'public'))+v[q['body']:]
    elif ix:
        for h in sorted(ix,key=lambda h:(last not in h,len(h)))[:2]:
            v=u[:i+lead]+u[j:]; v=re.sub(r'(?m)^[ \t]*(class|struct)\s+'+last+r'\s*;[^\n]*\n','',v)
            yield 'member_call_header',v if '"%s"'%h in v else insert_after_includes(v,'#include "%s"'%h)
    else:
        ps=full.split('::'); ns=set(hdridx()['ns'])
        if all('::'.join(ps[:k+1]) in ns for k in range(len(ps)-1)):
            ff=missing_fwds(t,p,g,i) or []
            c='\n'.join(ff+[' '.join('namespace %s {'%n for n in ps[:-1])+(' class %s { public: %s };'%(ps[-1],decl(g,'public')))+' }'*(len(ps)-1)])
            yield 'member_call_newclass',u[:i+lead]+c+u[j:]
def r_std(t,p,x,g):
    """a local container template without its allocator parameter gets it"""
    if g.count('?$allocator@')<=x.count('?$allocator@'): return
    b=B(t); ms=list(re.finditer(r'template\s*<\s*(?:class|typename)\s+(\w+)\s*>(\s*)(class|struct)(\s+)(vector|list|deque|set|_List_base|_Vector_base|_Deque_base)\b(?=\s*[:{;])',b))
    if not ms: return
    u=t; seen=set()
    for m in reversed(ms): 
        first=m is [q for q in ms if q.group(5)==m.group(5)][0]
        al=', class A_ = std::allocator<%s> >'%m.group(1) if first else ', class A_>'
        body=t[m.end():]; 
        u=u[:m.start()]+'template <class %s%s%sclass%s%s'%(m.group(1),al,m.group(2) or ' ',m.group(4),m.group(5))+u[m.end():]
        if m.group(3)=='struct':
            k=u.find('{',m.start()); sc=u.find(';',m.start())
            if k>=0 and (sc<0 or k<sc): u=u[:k+1]+' public:'+u[k+1:]
    if not re.search(r'\bclass\s+allocator\b|\bstruct\s+allocator\b',B(t)): u=insert_before_top(u,ms[0].start(),'namespace std { template <class T> class allocator; }')
    yield 'std_allocator',u
    for l2,w in redeclare(u,p,x,g): yield 'std_allocator+'+l2,w

# ---------- calls: other signature, other class ----------
SCAL={'int':4,'long':4,'unsigned int':4,'unsigned long':4,'short':2,'unsigned short':2,'char':1,'unsigned char':1,'signed char':1,'bool':1,'wchar_t':2,'float':4,'double':8,'__int64':8,'unsigned __int64':8}
def shape(ty):
    s=ty.strip()
    if s.endswith('*') or s.endswith('* const'): return 'p'
    if s.endswith('&'): return 'r'
    if s in SCAL: return 'f' if s in('float','double') else 'i'
    if s.startswith('enum '): return 'i'
    if s=='void': return 'v'
    return 'c'
def adapt1(arg,a,b,force=False):
    """argument text for parameter type b, written for parameter type a; None when no cast keeps the value"""
    if a==b and not force: return arg
    x,y=shape(a),shape(b); T=cxx(b)
    simple_=re.fullmatch(r'[\w.>\-\[\]]+',arg)
    if x==y=='p': return '(%s)%s'%(T,arg if simple_ else '(%s)'%arg)
    if x==y=='r': return '(%s)%s'%(T,arg if simple_ else '(%s)'%arg)
    if x=='p' and y=='r': return ('*(%s*)%s'%(cxx(b[:-1].strip()),arg if simple_ else '(%s)'%arg))
    if x=='r' and y=='p': return '(%s)&%s'%(T,arg if simple_ else '(%s)'%arg)
    if x==y=='i':
        sa=SCAL.get(a,4); sb=SCAL.get(b,4)
        if sa==sb: return '(%s)%s'%(T,arg if simple_ else '(%s)'%arg)
        return None
    if x==y=='f' and a==b: return arg
    if {x,y}=={'i','p'}: return '(%s)%s'%(T,arg if simple_ else '(%s)'%arg)
    return None
def adaptret(call,a,b,used):
    """expression of type a from a call that returns b"""
    if a==b or not used or a=='': return call
    x,y=shape(a),shape(b); T=cxx(a)
    if x=='v' : return call
    if x==y and x in 'pr': return '(%s)%s'%(T,call)
    if x=='p' and y=='r': return '(%s)&%s'%(T,call)
    if x=='r' and y=='p': return '*(%s*)%s'%(cxx(a[:-1].strip()),call)
    if x==y=='i' and SCAL.get(a,4)==SCAL.get(b,4): return '(%s)%s'%(T,call)
    if {x,y}=={'i','p'} and SCAL.get(a,4)==4==SCAL.get(b,4): return '(%s)%s'%(T,call)
    return None
def used_after(b,i,j):
    """is the value of the expression b[i:j] used?"""
    k=i-1
    while k>=0 and b[k].isspace(): k-=1
    m=j
    while m<len(b) and b[m].isspace(): m+=1
    return not ((k<0 or b[k] in ';{})' or b[:k+1].endswith('else')) and m<len(b) and b[m]==';')
def objexpr(b,i):
    """start of the postfix expression that ends just before offset i (at -> or .)"""
    k=i
    while True:
        while k>0 and b[k-1].isspace(): k-=1
        if k and b[k-1] in ')]':
            c=b[k-1]; o={')':'(',']':'['}[c]; d=0
            while k>0:
                k-=1
                if b[k]==c: d+=1
                elif b[k]==o:
                    d-=1
                    if d==0: break
            while k>0 and b[k-1].isspace(): k-=1
            if k and (b[k-1].isalnum() or b[k-1] in '_)]>'):
                if b[k-1].isalnum() or b[k-1]=='_' : pass
                else: continue
            else: break
        s=k
        while s>0 and (b[s-1].isalnum() or b[s-1]=='_'): s-=1
        if s==k: break
        k=s; q=k
        while q>0 and b[q-1].isspace(): q-=1
        if b[max(0,q-2):q]=='->' : k=q-2; continue
        if q and b[q-1]=='.': k=q-1; continue
        if b[max(0,q-2):q]=='::': k=q-2; continue
        break
    return k
def incode(b,ss,q):
    """True when offset q is inside a function body, or in the initialiser list or arguments that lead to one: not a declaration"""
    k=max(b.rfind(';',0,q),b.rfind('{',0,q),b.rfind('}',0,q))+1
    if re.search(r'\)\s*:(?!:)',b[k:q]) and '(' in re.split(r'\)\s*:(?!:)',b[k:q],maxsplit=1)[1]+b[q:q+80]: return True
    st=[]
    for m in re.finditer(r'[{}]',b[:q]):
        if m.group()=='{': st.append(m.end())
        elif st: st.pop()
    if not st: return False
    return not any(s['body']==st[-1] for s in ss)
def r_call(t,p,x,g):
    """general form: the wrong declaration goes, the right one is taken from the shared header or declared, and every call is written for it"""
    d,e=parse(x),parse(g)
    fromfree=d['st'] in('free','c'); tofree=e['st']=='free'; tostat=e['st']=='static'
    if e['st']=='c' or e['name'].startswith(('<ctor>','`')): return
    if d['name'].startswith(('<ctor>','`','operator')): return
    if '<' in e['cls'] and not tofree and e['cls']!=d['cls'] and False: return
    b=B(t); nsp=[(s['body'],s['end']) for s in src.scopes(b) if s['kind']=='namespace']
    SS=src.scopes(b)
    clsp=[(s['body'],s['end']) for s in src.scopes(b) if s['kind']!='namespace']
    f=mname(d) if not d['st']=='c' else d['comps'][-1]
    if f.startswith('~'): 
        return
    dep=lambda q:b.count('{',0,q)-b.count('}',0,q)-sum(1 for y,z in nsp if y<=q<z)
    if fromfree: D=[(None,m.start()) for m in re.finditer(r'(?<![\w~.>:])'+re.escape(f)+r'\s*\(',b) if dep(m.start())==0]
    else: D=find_member(t,simple(d['comps'][-2]),f)
    D=[(s,q,stmt(t,q)) for s,q in D]
    only=None
    if len(D)>1:
        need=[q[1].split('::')[-1] for w in d['params'] for q in toks(w) if q[1] and q[1] not in BASICW and '<' not in q[1]] or [w for w in d['params'] if w in SCAL]
        D=[q for q in D if q[2] and all(re.search(r'\b'+w.split()[-1]+r'\b',b[q[2][0]:q[2][1]]) for w in need) and len(args(b,b.index('(',q[1]))[0] or [])==(0 if d['params']==['void'] else len(d['params']))]
        if len(D)>1:          # overloads: the one whose parameter types read the same
            tail=lambda s:re.sub(r'\b(?:\w+::)+','',s)
            def norm(s):
                s=re.sub(r'\b(class|struct|enum|union)\s+','',re.sub(r'=.*','',s)).strip(); s=re.sub(r'(?<=[*&\s])(?!const\b|int\b|char\b|long\b|short\b)\w+$','',s).strip() if len(re.findall(r'\w+',re.sub(r'\b(const|unsigned|signed)\b','',s)))>1 else s
                c='const' in s; s=re.sub(r'\s+','',re.sub(r'\bconst\b','',s)); return ('const ' if c else '')+tail(s).replace('unsignedint','uint').replace('unsignedlong','ulong')
            wn=[norm(cxx(w)) for w in d['params'] if w!='void']; D=[q for q in D if [norm(t[y:z]) for y,z in args(b,b.index('(',q[1]))[0] or []]==wn]
        if len(D)==1 and D[0][2] and not D[0][2][2]:
            i_,j_,_=D[0][2]; tt=t[:i_]+re.sub(r'[^\n]',' ',t[i_:j_])+t[j_:]
            un_,de_,er_=names(tt,FL[0]); only=set()
            for l in er_ or []:
                m=re.search(r'\.cpp\((\d+),',l)
                if m: only.add(int(m.group(1)))
    if len(D)!=1 or not D[0][2] or D[0][2][2]: return
    s0,q0,(i0,j0,_)=D[0]; cret='int'; cpar=None
    if d['st']=='c':
        h=re.sub(r'^\s*extern\s*"C"\s*','',t[i0:q0].strip()); cret=re.sub(r'\b(__cdecl|__fastcall|__stdcall|extern|FABLE_\w+)\b','',h).strip() or 'int'
        a,_e=args(b,b.index('(',q0)); cpar=[]
        for y,z in a or []:
            q=re.sub(r'(?<=[*&\s])\w+\s*$','',t[y:z].strip()).strip() if not re.fullmatch(r'(?:const\s+)?(?:unsigned\s+)?\w+\s*[*&]*',t[y:z].strip()) else t[y:z].strip()
            q=re.sub(r'^const\s+(\w+)\s*([*&])',r'\1 const\2',q); q=re.sub(r'\s+([*&])',r'\1',q)
            if q!='void': cpar.append(q)
        cret=re.sub(r'\s+([*&])',r'\1',cret)
    allm=[m for m in re.finditer(r'(?<![\w~])'+re.escape(f)+r'\s*\(',b) if m.start()!=q0 and incode(b,SS,m.start())]
    if only is not None: allm=[m for m in allm if b.count('\n',0,m.start())+1 in only]
    if not allm: return
    npx=[] if d['params']==['void'] or d['st']=='c' else list(d['params']); npe=[] if e['params']==['void'] else list(e['params'])
    full=e['cls'].replace("`anonymous namespace'::",''); me=mname(e); u=t
    if '<' in e['name'] and not e['name'].startswith(('<','operator')): me=me+'< '+cxx(e['name'][e['name'].index('<')+1:e['name'].rindex('>')]).strip()+' >'
    for m in reversed(allm):
        a,en=args(b,m.end()-1)
        if a is None: return
        A=[t[y:z].strip() for y,z in a]; beg=m.start(); obj=None
        if not fromfree:
            k=beg
            while k>0 and b[k-1].isspace(): k-=1
            if b[max(0,k-2):k]=='->': s=objexpr(b,k-2); obj=t[s:k-2].strip(); beg=s
            elif b[k-1:k]=='.': s=objexpr(b,k-1); obj='&'+t[s:k-1].strip(); beg=s
            elif b[max(0,k-2):k]=='::':
                k2=k-2
                while k2>0 and (b[k2-1].isalnum() or b[k2-1] in '_:'): k2-=1
                beg=k2; kk=k2
                while kk>0 and b[kk-1].isspace(): kk-=1
                if b[max(0,kk-2):kk]=='->': s=objexpr(b,kk-2); obj=t[s:kk-2].strip(); beg=s
                elif b[kk-1:kk]=='.': s=objexpr(b,kk-1); obj='&'+t[s:kk-1].strip(); beg=s
                else: obj='this'
            else: obj='this'
            if d['st']=='static': obj=None
        P=list(npx)
        if d['st']=='c': P=list(cpar)
        if len(P)!=len(A): return
        # one list of (text, type) of everything passed: this first
        L=([(obj,'void*')] if obj is not None else [])+list(zip(A,P))
        want=([] if (tofree or tostat) else ['this'])+npe
        if len(L)==len(want)+1 and fromfree and not tofree and not tostat: L=[L[0]]+L[2:]          # the unused edx argument of a __fastcall stand-in
        elif len(L)==len(want)+1 and not fromfree and tofree and False: pass
        if len(L)!=len(want): return
        out=[]
        for (tx,ty),w in zip(L,want):
            if w=='this': out.append(tx); continue
            if ty=='void*' and tx==obj:
                z=tx if tx!='this' or shape(w)!='r' else 'this'
                if shape(w)=='p': z='(%s)%s'%(cxx(w),tx)
                elif shape(w)=='r': z='*(%s*)(%s)'%(cxx(w[:-1].strip()),tx)
                else: return
            else: z=adapt1(tx,ty,w)
            if z is None: return
            out.append(z)
        if tofree: call=(e['cls']+'::' if e['cls'] and "`" not in e['cls'] else '')+me+'('+', '.join(out)+')'
        elif tostat: call=full+'::'+me+'('+', '.join(out)+')'
        else:
            o=out[0]
            if o=='this' and s0 is not None and s0['name']==full.split('::')[-1]: head='this->'
            else: head='((%s*)%s)->'%(cxx(full),o if re.fullmatch(r'&?[\w.>\-\[\]]+',o) else '(%s)'%o)
            call=head+(cxx(full)+'::' if e['st']=='virtual' else '')+me+'('+', '.join(out[1:])+')'
        z=adaptret(call,d['ret'] if d['st']!='c' else cret,e['ret'],used_after(b,beg,en))
        if z is None: return
        if z!=call and b[en:en+2] in('->','[') or z!=call and b[en:en+1] in('.','['): z='('+z+')'
        elif z!=call: z='('+z+')'
        u=u[:beg]+z+u[en:]
    # the old declaration
    bb=B(t); off=len(u)-len(t)
    # calls before the declaration do not exist, so offsets up to j0 stand, unless inline calls precede it
    if any(m.start()<i0 for m in allm): return
    lead=re.match(r'\s*',bb[i0:j0]).end(); pre,post=u[:i0+lead],u[j0:]
    dl=decl(g)
    if not dl: return
    if tofree:
        nsn=[c for c in e['cls'].split('::') if c]
        inside=[q for q in src.scopes(b) if q['kind']=='namespace' and q['body']<=i0<q['end']]
        if len(nsn)==1 and s0 is None and inside and inside[-1]['name']==nsn[0]: w=dl
        elif inside and s0 is None: return
        else: w=' '.join('namespace %s {'%n for n in nsn if '`' not in n)+(' namespace {' if '`' in e['cls'] else '')+' '+dl+' '+'}'*len(nsn) if nsn else dl
        ff=missing_fwds(t,p,g,i0) or []
        if s0 is None: v=pre+w.strip()+post
        else: v=insert_before_top(pre+post,i0,w.strip())
        for q in ff: v=insert_before_top(v,i0,q)
        yield 'call_free',v
        if '<' in e['name']:
            v=pre+post
            for q in ff: v=insert_before_top(v,i0,q)
            yield 'call_free_included',v
        if ff and any('template' in q and 'std' in q for q in ff): yield 'call_free',insert_after_includes(insert_before_top(pre+post,i0,w.strip()) if s0 is not None else pre+w.strip()+post,'#include "stlport/fable_containers.h"')
        for h in [h for h in fnidx().get((e['cls'],me),[])][:2]:
            yield 'call_free_header',insert_after_includes(pre+post,'#include "%s"'%h) if '"%s"'%h not in t else pre+post
        return
    last=re.sub(r'<.*','',e['cls'].split('::')[-1] if '<' not in e['cls'] else e['comps'][-2])
    outer='::'.join(e['comps'][:-2]); key=(outer+'::' if outer else '')+last
    here=[q for q in src.scopes(B(pre+post)) if q['name']==last and q['kind']!='namespace' and q['path']==[simple(c) for c in e['comps'][:-1]]]
    if here:
        q=here[0]; v=pre+post
        if find_member(v,last,me) and False: return
        ff=missing_fwds(t,p,g,i0) or []
        va=e['acc'] or 'public'; d0_=re.sub(r'^(?:public|protected|private): ','',dl); v=v[:q['body']]+' %s: %s %s:'%(va,d0_,'private' if q['kind']=='class' else 'public')+v[q['body']:]
        for f_ in ff: v=insert_before_top(v,q['start'],f_)
        yield 'call_local',v
        return
    v0=pre+post
    inc=set(re.findall(r'#\s*include\s*"([^"]+)"',t))
    ix=[h for h in hdridx()['ix'].get(key,[]) if h.startswith(('engine/','libpk/','stlport/','fable_'))]
    if not ix and e['comps'][0]=='std' and last in STLH: ix=[STLH[last][0]]
    ffh=missing_fwds(t,p,g,i0) or []
    if any(q['name']==last and q['kind']!='namespace' for h in src.closure(p) for q in src.sc(h)): yield 'call_included',v0
    for h in sorted(ix,key=lambda h:(last not in h,len(h)))[:2]:
        if h in inc: continue
        fh=[q for q in (missing_fwds(t,p,g,i0) or []) if h not in q]
        yield 'call_header',insert_after_includes(re.sub(r'(?m)^[ \t]*(class|struct)\s+'+last+r'\s*;[^\n]*\n','',v0),'\n'.join(['#include "%s"'%h]+fh))
    if '<' not in e['cls']:
        for m_,w in with_decl(v0,key,p,g):
            for q in ffh:
                if last not in q: w=insert_before_top(w,i0,q)
            yield 'call_header+decl:'+m_,w
    if not ix and '<' not in e['cls']:
        ps=e['cls'].split('::'); ns=set(hdridx()['ns'])
        if all('::'.join(ps[:k+1]) in ns for k in range(len(ps)-1)):
            ff=missing_fwds(t,p,g,i0) or []
            c=ff+[' '.join('namespace %s {'%n for n in ps[:-1])+(' class %s { %s: %s };'%(ps[-1],e['acc'] or 'public',re.sub(r'^(?:public|protected|private): ','',dl)))+' }'*(len(ps)-1)]
            v=v0
            for q in c: v=insert_before_top(v,i0,q)
            yield 'call_newclass',v
@functools.lru_cache(None)
def fnidx():
    """(namespace, function) -> headers that declare it free"""
    r=collections.defaultdict(list)
    for dp,_,fs in os.walk(W+'/rebuild/include'):
        for f in fs:
            if not f.endswith(('.h','.hpp')): continue
            q=dp+'/'+f; b=src.load(q)[1]
            for m in re.finditer(r'(?<![\w~.>:])(\w+)\s*\([^;{}]*\)\s*[;{]',b):
                if src.depth0(q,m.start()):
                    nsn='::'.join(s['name'] for s in sorted((s for s in src.sc(q) if s['kind']=='namespace' and s['body']<=m.start()<s['end']),key=lambda s:s['start']))
                    r[(nsn,m.group(1))].append(os.path.relpath(q,W+'/rebuild/include'))
    return r
SW=re.compile(r'^[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b([^\n]*)',re.M)
def r_switch(t,p,x,g):
    """the class is in a shared header: an opt-in the header already has changes the declaration"""
    d=parse(x)
    if d['st'] in('free','c') : cls=''
    else: cls=re.sub(r'<.*','',d['comps'][-2])
    f=mname(d); L=[]
    for h in src.closure(p):
        txt,b=src.load(h)
        if cls and not any(s['name']==cls and s['kind']!='namespace' for s in src.sc(h)): continue
        hit=[m.start() for m in re.finditer(r'(?<!\w)'+re.escape(f)+r'\s*\(',b)]
        if not hit: continue
        st=[];spans=[]
        for m in SW.finditer(txt):
            k,c=m.group(1),m.group(2)
            if k in('if','ifdef','ifndef'): st.append([m.start(),c])
            elif k=='elif' and st: st[-1][1]+=' '+c
            elif k=='endif' and st: s=st.pop(); spans.append((s[0],m.end(),s[1]))
        for a,z,c in spans:
            if any(a<=q<z for q in hit):
                for n in re.findall(r'FABLE_\w+',c):
                    if n not in L: L.append((n)) 
    i=re.search(r'^[ \t]*#[ \t]*include\b',t,re.M)
    if not i: return
    for n in L[:24]:
        if n.endswith('_H') or re.search(r'#\s*define\s+'+n+r'\b',t): continue
        yield 'switch:'+n,t[:i.start()]+'#define %s\n'%n+t[i.start():]
def ctor_args(u,c,d,e,skip=(-1,-1)):
    """every place where an object of class c is made: the arguments are written for the other parameter types"""
    b=B(u); SS=src.scopes(b); full=e['cls']
    for m in reversed(list(re.finditer(r'(?<![\w~])(?:\w+::)*'+re.escape(c)+r'(\s+\w+)?\s*\(',b))):
        if skip[0]<=m.start()<skip[1]: continue
        if not incode(b,SS,m.start()) and not re.search(r'[=,(:]\s*$|\bnew\s*$|\breturn\s*$',b[max(0,m.start()-12):m.start()]): continue
        a,en=args(b,m.end()-1)
        P=[] if d['params']==['void'] else d['params']; Q=[] if e['params']==['void'] else e['params']
        if a is None or len(a)!=len(P): continue
        z=[adapt1(q,v,w) for q,v,w in zip([u[y:z].strip() for y,z in a],P,Q)]
        if None in z: return None
        u=u[:m.end()]+', '.join(z)+u[en-1:]
    return u
def r_ctor(t,p,x,g):
    """a constructor declared with other parameter types: the right declaration, arguments cast where the object is made"""
    d,e=parse(x),parse(g)
    if not d['name'].startswith('<ctor>') or not e['name'].startswith('<ctor>') or d['comps'][-2]!=e['comps'][-2] or len(d['params'])!=len(e['params']): return
    c=simple(d['comps'][-2]); D=[(s,q,stmt(t,q)) for s,q in find_member(t,c,c)]
    D=[q for q in D if q[2] and not q[2][2]]
    if len(D)!=1: return
    s0,q0,(i0,j0,_)=D[0]; b=B(t); u=t
    for m in reversed(list(re.finditer(r'(?<![\w~])'+re.escape(c)+r'(\s+\w+)?\s*\(',b))):
        if i0<=m.start()<j0: continue
        a,en=args(b,m.end()-1)
        if a is None or len(a)!=len(d['params']): continue
        A=[t[y:z].strip() for y,z in a]; z=[adapt1(q,v,w) for q,v,w in zip(A,d['params'],e['params'])]
        if None in z: return
        u=u[:m.end()]+', '.join(z)+u[en-1:]
    dl=decl(g,curacc(t,s0,q0))
    if not dl: return
    off=len(u[:])-len(t)
    if B(u)[i0:j0]!=b[i0:j0]: return
    lead=re.match(r'\s*',b[i0:j0]).end(); v=u[:i0+lead]+dl+u[j0:]
    for f_ in missing_fwds(t,p,g,i0) or []: v=insert_before_top(v,i0,f_)
    yield 'ctor',v
STLH={'list':('stlport/fable_containers.h',['FABLE_RETAIL_STLP_LIST']),'vector':('stlport/fable_containers.h',[]),'_Vector_base':('stlport/fable_containers.h',[]),'_Rb_tree':('stlport/fable_map.h',[]),'map':('stlport/fable_map.h',[]),'set':('stlport/fable_map.h',[]),'_Rb_global':('stlport/fable_map.h',[]),'deque':('stlport/fable_deque.h',[]),'_Deque_base':('stlport/fable_deque.h',[])}
STLH['_List_base']=STLH['list']
WORD={'clear':'CLEAR','_M_erase':'ERASE','_M_insert_overflow':'INSERT_OVERFLOW','_M_fill_insert':'FILL_INSERT','push_back':'PUSH_BACK','erase':'ERASE','resize':'RESIZE','insert_unique':'INSERT_UNIQUE','find':'FIND','lower_bound':'LOWER_BOUND','_M_insert':'INSERT','reserve':'RESERVE','<ctor>':'CTOR','<dtor>':'DTOR','operator=':'ASSIGN','_M_increment':'INCREMENT','_Rebalance_for_erase':'REBALANCE','insert':'INSERT','_M_clear':'CLEAR','_M_lower_bound':'LOWER_BOUND','_M_upper_bound':'UPPER_BOUND','_M_copy':'COPY'}
@functools.lru_cache(None)
def macros(h):
    t=src.load(W+'/rebuild/include/'+h)[0]; r=[]
    for m in re.findall(r'\bFABLE_RETAIL_\w+',t):
        if m not in r: r.append(m)
    return r
def r_stl(t,p,x,g):
    """a call on a stand-in container becomes the call of the STLport member; the shared header with the opt-in that keeps the member out of line"""
    e=parse(g)
    if e['comps'][0]!='std' or len(e['comps'])<3 or e['st']=='free': return
    c=simple(e['comps'][-2])
    if c not in STLH: return
    h,ms=STLH[c]; w=WORD.get(e['name'],WORD.get(simple(e['name'])))
    if not w or '"%s"'%h in t: return
    opt=[m for m in macros(h) if w in m and 'OUTOFLINE' in m and len(m)<70][:7]
    for lab,v in r_call(t,p,x,g):
        if not lab.startswith(('call_header','call_included')): continue
        v=v.replace('#include "%s"\n'%h,''); 
        for o in [None]+opt:
            yield 'stl_header'+(':'+o if o else ''),insert_after_includes(v,'\n'.join(['#define '+m for m in ms+([o] if o else [])]+['#include "%s"'%h]))
def r_tclass(t,p,x,g):
    """a stand-in class that is an instance of a container: the instance from the shared header takes its place everywhere"""
    d,e=parse(x),parse(g)
    if d['st'] in('free','c') or e['st'] in('free','c') or '<' not in e['cls'] or '<' in d['cls'] or '::' in d['cls']: return
    c1=d['cls']; b=B(t); defs=[q for q in src.scopes(b) if q['name']==c1 and q['kind']!='namespace']
    if len(defs)!=1: return
    q=defs[0]
    if b[:q['start']].count('{')!=b[:q['start']].count('}'): return
    en=b.find(';',q['end'])+1; u=t[:q['start']]+t[en:]
    c2=simple(e['comps'][-2]); inst=cxx(e['cls'])
    u=re.sub(r'(?m)^[ \t]*(class|struct)\s+'+c1+r'\s*;[^\n]*\n','',u); u=sub_ident(u,c1,inst)
    fx,fe=mname(d),mname(e)
    if fx!=fe and fe not in('~'+c2,c2): u=sub_ident(u,fx,fe)
    ff=missing_fwds(t,p,g,0) or []
    if c2 in STLH and e['comps'][0]=='std':
        h,ms=STLH[c2]; w=WORD.get(e['name'],WORD.get(simple(e['name']),WORD.get(re.sub(r'<(ctor|dtor)>.*',r'<\1>',e['name']),'')))
        opt=[m for m in macros(h) if w and w in m and 'OUTOFLINE' in m and len(m)<70][:8]
        for o in [None]+opt: yield 'tclass_header'+(':'+o if o else ''),insert_after_includes(u.replace('#include "%s"\n'%h,''),'\n'.join(['#define '+m for m in ms+([o] if o else [])]+['#include "%s"'%h]+ff))
    else:
        key='::'.join(e['comps'][:-2]+[c2]); ix=[h for h in hdridx()['ix'].get(key,[]) if h.startswith(('engine/','libpk/','fable_'))]
        for h in sorted(ix,key=lambda h:(c2+'.h' not in h,len(h)))[:2]: yield 'tclass_header',insert_after_includes(u,'\n'.join((['#include "%s"'%h] if '"%s"'%h not in t else [])+ff))
def defhead(t,g,d,q,cl):
    """text with the header of the definition whose name stands at q written from the name g"""
    b=B(t); a,en=args(b,b.index('(',q)); e=parse(g)
    if a is None: return None
    i=q
    while i>0 and b[i-1] not in ';}{' and not (b[i-1]=='\n' and b[b.rfind('\n',0,i-1)+1:i].lstrip().startswith(('#',))): i-=1
    lead=re.match(r'\s*',b[i:q]).end()
    P=[] if e['params']==['void'] else e['params']; N=[]
    for y,z in a:
        m=re.search(r'(\w+)\s*(?:\[\s*\w*\s*\])?\s*$',b[y:z]); s=t[y:z].strip()
        N.append(m.group(1) if m and not re.fullmatch(r'(?:const\s+)?(?:unsigned\s+)?\w+(?:\s*[*&])?',s) else '')
    if [s for s in N if s]==[] and a and len(P)==len(a): N=['']*len(a)
    if len(P)!=len(a): return None
    m=re.match(r'\s*const\b',b[en:]); en2=en+(m.end() if m else 0)
    name=mname(e); ret='' if name.lstrip('~')==simple(e['comps'][-2]) and e['name'].startswith('<') else cxx(e['ret'])+' '
    conv={'__fastcall':'__fastcall ','__stdcall':'__stdcall '}.get(e['conv'],'')
    h=ret+conv+(e['cls'].replace("`anonymous namespace'::",'')+'::' if e['cls'] else '')+name+'('+', '.join(cxx(w)+(' '+n if n else '') for w,n in zip(P,N))+')'+(' const' if e['this_cv']=='const' else '')
    st=stmt(t,q); rest=t[en2:]; OP=[] if d['params']==['void'] else d['params']
    if st and st[2] and len(OP)==len(P):
        body=t[en2:st[1]]; bb=b[en2:st[1]]
        for w,o,n in zip(P,OP,N):
            if not n or w==o: continue
            z=adapt1(n,w,o)
            if z is None: continue
            for m in reversed(list(re.finditer(r'(?<![\w.])(?<!->)'+re.escape(n)+r'\b',bb))):
                k=m.start(); amp=bb[:k].rstrip()[-1:]=='&' and bb[:k].rstrip()[-2:]!='&&'
                if amp: continue
                body=body[:k]+'('+z+')'+body[m.end():]
            bb=B(body)
        if d['ret'] and e['ret'] and d['ret']!=e['ret'] and shape(d['ret'])!='v':
            for m in reversed(list(re.finditer(r'\breturn\b\s*([^;]+);',bb))):
                z=adapt1('('+body[m.start(1):m.end(1)]+')',d['ret'],e['ret'])
                if z: body=body[:m.start(1)]+z+body[m.end(1):]
        rest=body+t[st[1]:]
    return t[:i+lead]+h+rest
def r_shim(t,p,x,g):
    """the row's function under its right name calls the old body, which becomes an inline function"""
    d,e=parse(x),parse(g)
    if e['st']=='c' or e['name'].startswith(('<ctor>','`')) or e['name'].startswith('<dtor>') and e['st']=='virtual' or d['name'].startswith(('<','`','operator')): return
    b=B(t); f=mname(d) if d['st']!='c' else d['comps'][-1]
    nsp=[(s['body'],s['end']) for s in src.scopes(b) if s['kind']=='namespace']
    dep=lambda q:b.count('{',0,q)-b.count('}',0,q)-sum(1 for y,z in nsp if y<=q<z)
    L=[m.start() for m in re.finditer(r'(?<![\w])'+re.escape(f)+r'\s*\(',b) if dep(m.start())==0]; L=[q for q in L if (stmt(t,q) or (0,0,False))[2]]
    if len(L)!=1: return
    q=L[0]; i,j,_=stmt(t,q); i+=re.match(r'\s*',b[i:q]).end(); head=t[i:q]
    if 'template' in head or 'inline' in head or 'static' in head: return
    a,en=args(b,b.index('(',q)); OP=[] if d['params']==['void'] else list(d['params'])
    if d['st']=='c':
        OP=[]
        for y,z in a or []:
            w=re.sub(r'(?<=[*&\s])\w+\s*$','',t[y:z].strip()).strip(); w=re.sub(r'^const\s+(\w+)\s*([*&])',r'\1 const\2',w); w=re.sub(r'\s+([*&])',r'\1',w)
            if w and w!='void': OP.append(w)
        dret=re.sub(r'\s+([*&])',r'\1',re.sub(r'\b(__cdecl|__fastcall|__stdcall|extern|FABLE_\w+)\b|"C"','',head).strip())
    else: dret=d['ret']
    P=[] if e['params']==['void'] else list(e['params']); N=['a%d'%(k+1) for k in range(len(P))]; member=e['st'] not in('free','static')
    have=([('this','void*')] if member else [])+list(zip(N,P)); old=(['this'] if d['st'] not in('free','static','c') else [])+OP
    if len(old)==len(have)+1 and d['conv'].endswith('fastcall') and member and len(old)>2-0: old=[old[0],'EDX']+old[2:]
    elif len(old)==len(have)+1 and d['conv'].endswith('fastcall') and member: old=[old[0],'EDX']
    if len([o for o in old if o!='EDX'])!=len(have): return
    out=[]; it=iter(have)
    for o in old:
        if o=='EDX': out.append('0'); continue
        n,w=next(it)
        if o=='this': out.append(('(%s*)%s'%(cxx(d['cls']),n)) if w=='void*' else '(%s*)%s'%(cxx(d['cls']),n) if shape(w)=='p' else '(%s*)&%s'%(cxx(d['cls']),n)); continue
        if w=='void*' and n=='this': z='(%s)this'%cxx(o) if shape(o)=='p' else '*(%s*)this'%cxx(o[:-1].strip()) if shape(o)=='r' else None
        else: z=adapt1(n,w,o)
        if z is None: return
        out.append(z)
    if d['st'] not in('free','static','c'): call='(%s)->%s(%s)'%(out[0],f,', '.join(out[1:]))
    else: call=(d['cls'].replace("`anonymous namespace'::",'')+'::' if d['cls'] and "`" not in d['cls'] else '')+f+'('+', '.join(out)+')'
    isv=e['ret'] in('','void') or e['name'].startswith('<dtor>')
    if not isv:
        if dret in('','void'): return
        z=adapt1(call,dret,e['ret'])
        if z is None: return
        call='return '+z
    tm='<' in e['name'] and not e['name'].startswith(('<','operator')); nm=mname(e); conv={'__fastcall':'__fastcall ','__stdcall':'__stdcall '}.get(e['conv'],'') if not member else ''
    if tm: nm+='< '+cxx(e['name'][e['name'].index('<')+1:e['name'].rindex('>')]).strip()+' >'
    if '`' in e['cls']: return
    hd=('template <> ' if tm or '<' in e['cls'] else '')+('' if e['name'].startswith('<') else cxx(e['ret'])+' ')+conv+(cxx(e['cls'])+'::' if e['cls'] else '')+nm+'('+', '.join(cxx(w)+' '+n for w,n in zip(P,N))+')'+(' const' if e['this_cv']=='const' else '')
    v=t[:i]+'__forceinline '+re.sub(r'^extern\s*"C"\s*','',t[i:j])+'\n\n'+hd+'\n{\n    '+call+';\n}\n'+t[j:]
    ff=missing_fwds(t,p,g,i) or []; dl=tmpl(e) if tm else decl(g)
    if not dl: return
    def put(v,L):
        for q_ in L: v=insert_before_top(v,i,q_)
        return v
    if e['st']=='free':
        ns=[c for c in e['cls'].split('::') if c]
        yield 'self_shim',put(put(v,[' '.join('namespace %s {'%n for n in ns)+' '+dl+' '+'}'*len(ns)]),ff)
        return
    last=re.sub(r'<.*','',e['comps'][-2]); outer='::'.join(e['comps'][:-2]); key=(outer+'::' if outer else '')+last
    here=[s for s in src.scopes(B(v)) if s['name']==last and s['kind']!='namespace' and s['path']==[simple(c) for c in e['comps'][:-1]]]
    if here:
        s=here[0]; va=e['acc'] or 'public'; d0_=re.sub(r'^(?:public|protected|private): ','',dl)
        yield 'self_shim',put(v[:s['body']]+' %s: %s %s:'%(va,d0_,'private' if s['kind']=='class' else 'public')+v[s['body']:],ff); return
    ix=[h for h in hdridx()['ix'].get(key,[]) if h.startswith(('engine/','libpk/','stlport/','fable_')) and '_quarantine' not in h]
    if not ix and e['comps'][0]=='std' and last in STLH: ix=[STLH[last][0]]
    if any(s['name']==last and s['kind']!='namespace' for h in src.closure(p) for s in src.sc(h)): yield 'self_shim_included',put(v,ff)
    for h in sorted(ix,key=lambda h:(last not in h,len(h)))[:2]:
        base=re.sub(r'(?m)^[ \t]*(class|struct)\s+'+last+r'\s*;[^\n]*\n','',v)
        fh='\n'.join(q for q in ff if h not in q and 'class %s;'%last not in q)
        for mac in ['']+[m for m in macros(h) if nm.upper() in m.upper()][:2]:
            yield 'self_shim_header'+(':'+mac if mac else ''),insert_after_includes(base,('#define %s\n'%mac if mac else '')+(fh+'\n' if fh else '')+'#include "%s"'%h)
    if '<' not in e['cls']:
        for m_,w in with_decl(v,key,p,g):
            for q in ff:
                if 'class %s;'%last not in q: w=insert_before_top(w,i,q)
            yield 'self_shim_header+decl:'+m_,w
    if not ix and '<' not in e['cls']:
        ps=e['cls'].split('::'); ns=set(hdridx()['ns'])
        if all('::'.join(ps[:k+1]) in ns for k in range(len(ps)-1)):
            yield 'self_shim_newclass',put(v,[' '.join('namespace %s {'%n for n in ps[:-1])+' class %s { %s: %s };'%(ps[-1],e['acc'] or 'public',re.sub(r'^(?:public|protected|private): ','',dl))+' }'*(len(ps)-1)]+ff)
def r_selftmpl(t,p,x,g):
    d,e=parse(x),parse(g)
    if e['st']!='free' or d['st']!='free' or '`' in e['cls']: return
    for lab,v in [('',t)]+[(a+'+',b) for a,b in r_types(t,x,g)]:
        b=B(v); f=mname(d); nsp=[(s['body'],s['end']) for s in src.scopes(b) if s['kind']=='namespace']
        dep=lambda q:b.count('{',0,q)-b.count('}',0,q)
        L=[m.start() for m in re.finditer(r'(?<![\w:])'+re.escape(f)+r'\s*\(',b) if dep(m.start())==0]
        L=[q for q in L if (stmt(v,q) or (0,0,False))[2]]
        if len(L)!=1: continue
        q=L[0]; i=stmt(v,q)[0]; i+=re.match(r'\s*',b[i:q]).end()
        if v[i:q].lstrip().startswith('template'): continue
        w=defhead(v,g,d,q,'')
        if not w: continue
        tg='< '+cxx(e['name'][e['name'].index('<')+1:e['name'].rindex('>')]).strip()+' >'
        k=w.index(mname(e)+'(',i); w=w[:i]+'template <> '+w[i:k]+mname(e)+tg+w[k+len(mname(e)):]
        dl=tmpl(e); ns=[n for n in e['cls'].split('::') if n]
        w=insert_before_top(w,i,' '.join('namespace %s {'%n for n in ns)+' '+dl+' '+'}'*len(ns))
        for f_ in missing_fwds(v,p,g,i) or []: w=insert_before_top(w,i,f_)
        yield lab+'self_specialization',w
def r_self(t,p,x,g):
    """the row's own function gets the right name: declaration and definition"""
    d,e=parse(x),parse(g)
    if '<' in e['comps'][-1] and not e['name'].startswith(('<','operator')): yield from r_selftmpl(t,p,x,g); return
    if e['st']=='c' or d['st']=='c': return
    fx,fe=mname(d),mname(e); b=B(t)
    member=d['st']!='free'; mem2=e['st']!='free'
    nsp=[(s['body'],s['end']) for s in src.scopes(b) if s['kind']=='namespace']
    dep=lambda q:b.count('{',0,q)-b.count('}',0,q)-sum(1 for y,z in nsp if y<=q<z)
    defs=[m.start() for m in re.finditer(r'(?<![\w])'+re.escape(fx)+r'\s*\(',b) if dep(m.start())==0]
    defs=[q for q in defs if (stmt(t,q) or (0,0,False))[2]]
    if member==mem2 and len(defs)==1:
        if member:
            c1,c2=simple(d['comps'][-2]),simple(e['comps'][-2]); T=[(t,c1,'')]
            if d['cls']!=e['cls']:
                T=[]
                if '::' not in e['cls'] and '::' not in d['cls'] and '<' not in e['cls']+d['cls'] and not re.search(r'\b(class|struct)\s+'+c2+r'\b[^;{]*\{',b): T=[(sub_ident(t,c1,c2),c2,'class_name+')]
            for u,c,lab in T:
                L=find_member(u,c,fx if fx.lstrip('~')!=c1 else fx.replace(c1,c)); L=[(s,q,stmt(u,q)) for s,q in L]; L=[q for q in L if q[2] and not q[2][2]]
                if len(L)!=1: continue
                s,q,(i,j,_)=L[0]; nd=decl(g,curacc(u,s,q))
                if not nd: continue
                bb=B(u); lead=re.match(r'\s*',bb[i:j]).end(); v=u[:i+lead]+nd+u[j:]
                fx2=fx if fx.lstrip('~')!=c1 else fx.replace(c1,c)
                dd=[m.start() for m in re.finditer(r'(?<![\w])'+re.escape(fx2)+r'\s*\(',B(v)) if m.start()>i+lead+len(nd) and (stmt(v,m.start()) or (0,0,False))[2]]
                if len(dd)<1: continue
                q=B(v).rfind(c,0,dd[0]) ; w=defhead(v,g,d,dd[0],c)
                if not w: continue
                for f_ in missing_fwds(u,p,g,i) or []: w=insert_before_top(w,i,f_)
                yield lab+'self_member',w
        else:
            if e['cls'] and e['cls']!=d['cls']: return
            q=defs[0]; w=defhead(t,g,d,q,'')
            if w:
                if fx!=fe: w=sub_ident(w,fx,fe)
                for f_ in missing_fwds(t,p,g,q) or []: w=insert_before_top(w,q-0 if q<len(w) else 0,f_)
                yield 'self_free',w
    if not member and mem2 and e['st']!='static' and len(defs)==1 and not e['name'].startswith(('<ctor>','`')) and '<' not in e['cls']:
        # void __fastcall C_dtor(C* self) -> C::~C()
        q=defs[0]; a,en=args(b,b.index('(',q)); st=stmt(t,q); c=simple(e['comps'][-2])
        if a is None or not a or len(a)-1!=(0 if e['params']==['void'] else len(e['params'])): return
        m=re.search(r'(\w+)\s*$',b[a[0][0]:a[0][1]]); 
        cs=[s for s in src.scopes(b) if s['name']==c and s['kind']!='namespace' and s['end']<q]
        if not m or not cs or '::' in e['cls']: return
        self_=m.group(1); body=t[en:st[1]]; body=sub_ident(body,self_,'this')
        rest=[re.search(r'(\w+)\s*$',b[y:z]) for y,z in a[1:]]
        if None in rest: return
        P=[] if e['params']==['void'] else e['params']; nm=mname(e)
        ret='' if e['name'].startswith('<') else cxx(e['ret'])+' '
        i=st[0]+re.match(r'\s*',b[st[0]:q]).end()
        head=ret+e['cls']+'::'+nm+'('+', '.join(cxx(w)+' '+r.group(1) for w,r in zip(P,rest))+')'+(' const' if e['this_cv']=='const' else '')
        v=t[:i]+head+body+t[st[1]:]; s=cs[-1]
        dl=decl(g,'private' if s['kind']=='class' else 'public')
        if dl: yield 'self_free2member',v[:s['body']]+' '+dl+v[s['body']:]
def cands(t,p,x,g):
    yield from r_dtor(t,x,g)
    yield from r_ctor(t,p,x,g)
    yield from r_std(t,p,x,g)
    yield from r_types(t,x,g)
    yield from redeclare(t,p,x,g)
    yield from r_class(t,p,x,g)
    for lab,v in list(r_types(t,x,g)):
        for l2,w in redeclare(v,p,x,g): yield lab+'+'+l2,w
    yield from r_drop(t,x,g)
    yield from r_free2member(t,p,x,g)
    yield from r_types_hdr(t,x,g)
    yield from r_call(t,p,x,g)
    yield from r_stl(t,p,x,g)
    yield from r_tclass(t,p,x,g)
    yield from r_switch(t,p,x,g)
def repair(t,err):
    m=re.search(r'\bdefine (FABLE_\w+)((?:,? (?:\()?and FABLE_\w+\)?)*)',err)
    if m:
        w=t
        for q in [m.group(1)]+re.findall(r'FABLE_\w+',m.group(2)): w=adddef(w,q)
        return w if w!=t else None
    m=re.search(r"(?:unknown type name|use of undeclared identifier|no type named|no template named) '(\w+)'",err)
    if not m: return None
    n=m.group(1); i=re.search(r'^[ \t]*#[ \t]*(include|define)\b',t,re.M); q=i.start() if i else 0
    if not i: 
        m=re.match(r'(?:[ \t]*//[^\n]*\n|[ \t]*\n)+',t); q=m.end() if m else 0
    if re.search(r'^(enum|class|struct|namespace|template <class T> class) '+n+r'\b',t[:q],re.M): return None
    if n in hdridx()['ns']: s='namespace %s { }'%n
    elif n in('CCountedPointer','CIntelligentPointer','CArray','CDefPointer'): s='template <class T> class %s;'%n
    elif re.match(r'E[A-Z]',n): s='enum %s { %s_Force32 = 0x7fffffff };'%(n,n)
    elif re.match(r'C[A-Z0-9]',n) or n.startswith('PK'): s='class %s;'%n
    else: return None
    return t[:q]+s+'\n'+t[q:]
FL=['']
def warns(t): return {w for w in V.shared_header_redefinitions(t)}
def row(u,path,fl,pairs,selfname,verbose=False,known=frozenset(),selfnew=None):
    t0=open(path,encoding='utf-8',errors='surrogateescape',newline='').read()
    crlf='\r\n' in t0; t=t0.replace('\r\n','\n')
    try: t.encode('utf-8')
    except UnicodeEncodeError: return None,{},{x:'source is not UTF-8' for x,_ in pairs}
    FL[0]=fl
    if selfnew: pairs=[(selfname,selfnew)]+list(pairs)
    u0,d0,e0=names(t,fl)
    if u0 is None: return None,{},{x:'clang cannot read the row: '+(e0[0][-160:] if e0 else '') for x,_ in pairs}
    X={nh(x) for x,_ in pairs}; T={nh(g) for _,g in pairs}; w0=warns(t); ok={}; bad={}
    seen=u0|d0; cur=(u0,d0)
    for x,g in pairs:
        nx,ng=nh(x),nh(g)
        if nx not in cur[0]|cur[1]:
            if nx in seen: ok[x]='with another edit'; continue
            hid=True
        else: hid=False
        why='no recipe fits'; k=0; whys=[]
        isself=bool(selfnew) and x==selfname
        gen=(lambda:(c for s in ((r_std(t,path,x,g),r_types(t,x,g),r_self(t,path,x,g),r_shim(t,path,x,g)) if isself else (cands(t,path,x,g),)) for c in s))
        it=gen()
        while True:
            try: lab,v=next(it)
            except StopIteration: break
            except (IndexError,ValueError,AttributeError,KeyError,TypeError) as z: why='recipe error '+repr(z)[:80]; break
            k+=1
            if k>45: break
            un,de,er=names(v,fl)
            for _r in range(7):          # a header or declaration that needs a type first: declare it and look again
                if un is not None or not er: break
                w=repair(v,er[0])
                if not w or w==v: break
                v=w; un,de,er=names(v,fl)
            if un is None: why='%s: %s'%(lab,(er[0].split('error:')[-1].strip()[:140] if er else 'clang')); continue
            if verbose: print(lab,sorted((un|de)-(cur[0]|cur[1])),sorted((cur[0]|cur[1])-(un|de)))
            if nx in un and nx not in de or (nx in de and not lab.startswith('self_shim') and not ((lab=='dtor_implicit' or lab.startswith('switch') and nx.startswith('??1')) and ng in un)): why=lab+': the old name is still used'; continue
            if hid:
                if lab!='dtor_implicit': why='clang does not show the old name'; continue
            if not isself and nx in u0 and ng not in un: why=lab+': the right name does not appear'+(' (only a copy in the row)' if ng in de else ''); continue
            if ng not in (de if isself else un|de): why=lab+': the right name does not appear'; continue
            new=(un|de)-(u0|d0); gone=(u0|d0)-(un|de)
            imp=lambda s:s.startswith(('??1','??0','??4','??_G','??_E','??_D','??_F'))
            nb={n for n in new if n not in T and not n.startswith(('??_R','??_7','??_8')) and not(n in de and (imp(n) or 'header' in lab))}
            if nb: why=lab+': other names change too: '+sorted(nb)[0][:120]; continue
            gb={n for n in gone if n not in X and not n.startswith(('??_R','??_7','??_8')) and not (n in d0 and imp(n)) and (not known or n in known)}
            if gb: why=lab+': another name goes: '+sorted(gb)[0][:120]; continue
            if selfname and nh(selfname) in d0 and nh(selfname) not in de and not (selfnew and nh(selfnew) in de): why=lab+': the row loses its own name'; continue
            if warns(v)-w0: why=lab+': shared header exists for a local class: '+str(sorted(warns(v)-w0)[0]); continue
            sc_=same_code(t,v,fl,pairs)
            if sc_ is None: lab+='|cl'
            else:
                sc_=[k for k in sc_ if k in d0 or k.startswith('-') and k[1:] in d0 or selfname and nh(selfname) in k]; sc_=[k for k in sc_ if not k.startswith(('-?dtor$','-___ehhandler','___ehhandler','?dtor$')) and not (k[:1]=='-' and imp(k[1:]))]
                if sc_: why=lab+': the code changes: '+sc_[0][:100]; continue
            t=v; cur=(un,de); ok[x]=lab; break
        if x not in ok: bad[x]=why
    if not ok: return None,{},bad
    return (t.replace('\n','\r\n') if crlf else t),ok,bad
def same_code(t0,t1,fl,pairs):
    a,b=asm(t0,fl),asm(t1,fl)
    if a is None or b is None: return None
    fa,fb=funcs(a),funcs(b); mp={nh(x):nh(g) for x,g in pairs}
    def mapd(L):
        out=[]
        for l in L:
            for x,g in mp.items():
                if x in l: l=l.replace('"%s"'%x,'"%s"'%g).replace(x,g)
            out.append(l.replace('"',''))
        return out
    fa={mp.get(k,k):mapd(v) for k,v in fa.items()}; fb={k:mapd(v) for k,v in fb.items()}
    return [k for k in fa if k in fb and fa[k]!=fb[k]]+['-'+k for k in fa if k not in fb and not k.startswith(('??1','??_G','??_E'))]
