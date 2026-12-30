#!/usr/bin/env python3
"""onename.py: writes the texts that give an address its one name, and proves them.
Use (after `source env1.sh`):
  python3 -B onename.py ROWS.txt WANT.tsv OUTDIR [ROUNDS]
    ROWS.txt  rows whose text may change (callers and homes)      WANT.tsv  address TAB the name that stays (all addresses of the kit)
    OUTDIR    gets rebuild/src/compiled/... for every row that came right, RESULT.tsv (row, grade, changes, what is left), and nothing for the others
  GRADE1=1    (optional) goes on after a grade 2 text and looks for one that changes names only
  STAGE0=DIR  (optional) texts to start from, before HEAD's (prepared texts)
How it works: a row's object is compared with Fable.exe: which name stands at which address. For each wrong name one edit is tried after the other (class, namespace or function name; class / struct
key; access, const and static; parameter and return types; a free function that is a member and back), the row is compiled again (0.1 s) and the compiler's own messages give the casts.
An edit counts only when grade.py gives grade 1 (object = HEAD's object but for names) or 2 (own function = Fable.exe, bytes and every target, all new copies = their homes).
It never touches headers, tests or tables."""
import sys
from grade import *
import dem
ID=r'[A-Za-z_]\w*'
MASK=re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',re.S)
def mask(t): return MASK.sub(lambda m:re.sub(r'[^\n]',' ',m[0]),t)
def csub(rx,rep,t,flags=0):
    """replace in code only (comments and strings stay)"""
    m=mask(t); o=[]; p=0
    for z in re.finditer(rx,m,flags):
        o.append(t[p:z.start()]); o.append(rep(z) if callable(rep) else z.expand(rep)); p=z.end()
    return ''.join(o)+t[p:]
def cpp(ty):
    """demangled type -> C++ text"""
    ty=re.sub(r'\b(class|struct|enum|union) ','',ty); ty=ty.replace("`anonymous namespace'::",''); ty=ty.replace('>>','> >').replace('>>','> >')
    ty=re.sub(r'\b(__cdecl|__fastcall|__stdcall|__thiscall)\b','\\1',ty)
    ty=re.sub(r'\s+(\*|&)',r'\1',ty); return ty
def keys(ty): return re.findall(r'\b(class|struct|enum|union) ((?:`[^\']*\'::|%s::)*%s)'%(ID,ID),ty)
def close(m,i,o='(',c=')'):
    d=0
    for k in range(i,len(m)):
        if m[k]==o: d+=1
        elif m[k]==c:
            d-=1
            if d==0: return k
    return -1
def tsplit(s):
    """top-level commas -> [(start, end)]"""
    o=[];d=0;b=0
    for i,ch in enumerate(s):
        if ch in '([{<': d+=1
        elif ch in ')]}': d-=1
        elif ch=='>' and s[i-1:i]!='-': d-=1
        elif ch==',' and d==0: o.append((b,i)); b=i+1
    if s[b:].strip(): o.append((b,len(s)))
    return o
def classes(t):
    """[(name, key, start of head, '{', '}')] of the class bodies in the text"""
    m=mask(t); o=[]
    for z in re.finditer(r'\b(class|struct)\s+(?:%s\s*::\s*)*(%s)(\s*<[^;{}()]*>)?\s*(?::(?!:)[^{;()]*)?\{'%(ID,ID),m):   # class X::Y {: the class is Y (30 Dec; it was read as X)
        b=z.end()-1; e=close(m,b,'{','}')
        if e>0: o.append((z[2],z[1],z.start(),b,e))
    return o
def cls_at(t,i):
    c=[x for x in classes(t) if x[3]<i<x[4]]; return max(c,key=lambda x:x[3]) if c else None
def decls(t,name,cls):
    """places of the declaration (or definition) of name: [(start, name start, '(', ')', end)] ; cls: inside this class, '' = file scope"""
    m=mask(t); o=[]
    for z in re.finditer(r'(?<![\w~])%s\s*(?:<[^(){};]*>)?\s*\('%re.escape(name),m):
        k=cls_at(t,z.start()); 
        if (k[0] if k else '')!=cls: continue
        i=z.end()-1; e=close(m,i)
        if e<0: continue
        q=re.match(r'\s*(const\b)?\s*(throw\s*\(\s*\))?\s*(:[^:;{][^;{]*)?([;{])',m[e+1:])
        s=max(m.rfind(';',0,z.start()),m.rfind('{',0,z.start()),m.rfind('}',0,z.start()),m.rfind('\n#',0,z.start()),-1)+1
        pre=m[s:z.start()]
        while re.match(r'\s*#',pre) and '\n' in pre: k_=pre.index('\n',pre.index('#'))+1; s+=k_; pre=pre[k_:]
        a=re.match(r'(\s*(public|private|protected)\s*:\s*(?!:))+',pre)
        if a: s+=a.end(); pre=m[s:z.start()]
        s+=len(pre)-len(pre.lstrip()); pre=m[s:z.start()]
        pre=re.sub(r'template\s*<[^{};()]*?>\s*(?=[\w:])','',pre) if 'template' in pre else pre
        if not q or '=' in pre or re.search(r'\breturn\b|[.>]$|::\s*$|[(,]',pre) : continue
        if not pre.strip() and cls!=name and '~' not in name: continue
        o.append((s,z.start(),i,e,e+1+q.end()))
    return o
def leaf(t,w):
    if re.search(r'(?m)^// Leaf:',t): return re.sub(r'(?m)^// Leaf:[^\n\r]*',lambda z:'// Leaf: '+w,t,count=1)
    nl='\r\n' if '\r\n' in t else '\n'; i=t.find('\n'); return t[:i+1]+'// Leaf: '+w+nl+t[i+1:] if t.startswith('//') else '// Leaf: '+w+nl+t
def token(t,a,b): return csub(r'(?<!\w)%s(?!\w)'%re.escape(a),lambda z:b,t)
def base(q): return re.sub(r'<.*','',q)
def wrapns(t,name,ns):
    """put class or function `name`, written at file scope, into the namespaces ns; other uses get the prefix"""
    m=mask(t); full='::'.join(ns+[name]); out=[]; p=0; spans=[]
    for c in classes(t):
        if c[0]==name and not cls_at(t,c[2]):
            e=m.find(';',c[4]); 
            if e<0 or m[c[4]+1:e].strip(): return None
            spans.append((c[2],e+1))
    for z in re.finditer(r'(?m)^[ \t]*(?:class|struct|enum)\s+%s\s*;'%name,m): spans.append((z.start(),z.end()))
    for d in decls(t,name,''):
        e=d[4]; 
        if m[e-1]=='{': e=close(m,e-1,'{','}')+1
        spans.append((d[0],e))
    if not spans: return None
    spans.sort(); tok='\1'
    for s,e in spans: out.append(re.sub(r'(?<![\w:])%s(?!\w)'%name,lambda z:full,'') or ''); 
    r='';p=0
    use=lambda x:csub(r'(?<![\w:~])%s(?!\w)'%name,lambda z:full,x)
    # work on the masked text as a whole: mark the kept spans
    segs=[]
    for s,e in spans:
        segs.append(('u',t[p:s])); segs.append(('d',t[s:e])); p=e
    segs.append(('u',t[p:])); big=''.join(x for _,x in segs); pos=0; keep=[]
    for k,x in segs:
        if k=='d': keep.append((pos,pos+len(x)))
        pos+=len(x)
    mm=mask(t); o=[]; q=0
    for z in re.finditer(r'(?<![\w:~.])%s(?!\w)'%name,mm):
        if any(a<=z.start()<b for a,b in keep): continue
        if mm[max(0,z.start()-2):z.start()]=='->': continue
        o.append((z.start(),z.end(),full))
    for a,b in keep: o.append((a,a,'namespace '+' { namespace '.join(ns)+' { ')); o.append((b,b,' '+'} '*len(ns)))
    o.sort(key=lambda x:(x[0],x[1])); r=''; q=0
    for a,b,x in o: r+=t[q:a]+x; q=b
    return r+t[q:]
def setkey(t,name,key):
    u=csub(r'\b(class|struct)(\s+)%s(?!\w)'%name,lambda z:key+z[2]+name,t)
    if key=='class':                                                            # members of a class are private without a label
        u=csub(r'(\bclass\s+%s\s*)(:\s*)?([^{;:(]*)\{(?!\s*public:)'%name,lambda z:z[1]+((': public '+z[3].replace('public ','').strip()+' ') if z[2] else z[3])+'{ public:',u)
    return u
def retype(t,old,new,cls,nm):
    """parameter and return types, const, static of the declaration(s) of nm as in the demangled new name"""
    o,n=dem.split(old),dem.split(new); D_=decls(t,nm,cls)
    if cls: D_+=[d for d in decls2(t,cls,nm)]
    if not D_ or n['args'] is None: return None
    for s,ns_,i,e,z in sorted(set(D_),reverse=True):
        ps=t[i+1:e]; sp=tsplit(mask(ps)); have=[ps[a:b] for a,b in sp]
        if len(have)==1 and have[0].strip()=='void': have=[]
        want=[] if n['args']==['void'] else n['args']; oa=[] if not o['args'] or o['args']==['void'] else o['args']
        if len(want)!=len(have): return None
        out=[]
        for k,(h,w) in enumerate(zip(have,want)):
            if k<len(oa) and oa[k]==w: out.append(h); continue
            q=re.match(r'^(.*?[\s*&>])?(%s)?\s*(=.*)?$'%ID,h.strip(),re.S); v=q[2] if q and q[1] and q[2] and q[2] not in('int','long','char','short','float','double','bool','unsigned','const') else ''
            if '(' in w: return None
            out.append((' ' if k else '')+cpp(w)+(' '+v if v else '')+(' '+q[3] if q and q[3] else ''))
        tail=t[e+1:z]
        if ('const' in n['const'])!=('const' in o['const']): tail=(' const'+tail) if 'const' in n['const'] else re.sub(r'^\s*const\b','',tail,count=1)
        head=t[s:ns_]
        if o['ret']!=n['ret'] and n['ret']:
            q=re.match(r'^((?:(?:static|virtual|inline|extern\s+"C"|extern|__declspec\([^)]*\)|template\s*<[^>]*>)\s+)*)(.*?)((?:\s*\b(?:__fastcall|__stdcall|__cdecl|FABLE_\w+)\b\s*)?(?:%s::)*\s*)$'%ID,head,re.S)
            if not q: return None
            head=q[1]+cpp(n['ret'])+(' ' if not q[3].startswith((' ','\n')) else '')+q[3]
        body=t[z:]
        if mask(t)[z-1]=='{':
            be=close(mask(t),z-1,'{','}')
            if be>0:
                x=t[z:be]
                for k,(h,w) in enumerate(zip(have,want)):
                    if k<len(oa) and oa[k].rstrip('const ').endswith('*') and w.endswith('&'):
                        v=re.search(r'(%s)\s*$'%ID,h)
                        if v: x=csub(r'(?<![\w.>])%s\s*->'%v[1],lambda q:v[1]+'.',x); x=csub(r'\*\s*%s(?!\w)'%v[1],lambda q:v[1],x); x=csub(r'(?<![\w.>&])%s(?![\w.])'%v[1],lambda q:'&'+v[1],x)
                    if k<len(oa) and oa[k].endswith('&') and w.rstrip('const ').endswith('*'):
                        v=re.search(r'(%s)\s*$'%ID,h)
                        if v: x=csub(r'&\s*%s(?!\w)'%v[1],lambda q:v[1],x); x=csub(r'(?<![\w.>])%s\s*\.'%v[1],lambda q:v[1]+'->',x)
                body=x+t[be:]
        t=t[:s]+head+t[ns_:i+1]+','.join(out)+')'+tail+body
    return t
def decls2(t,cls,nm):
    """definition Cls::nm(...) at file scope"""
    m=mask(t); o=[]
    for z in re.finditer(r'(?<!\w)%s\s*::\s*(%s)\s*\('%(re.escape(cls),re.escape(nm)),m):
        i=z.end()-1; e=close(m,i); q=re.match(r'\s*(const\b)?\s*(:[^:;{][^;{]*)?([{])',m[e+1:]) if e>0 else None
        if not q: continue
        s=max(m.rfind(';',0,z.start()),m.rfind('}',0,z.start()),m.rfind('{',0,z.start()))+1
        l=m.rfind('\n',0,z.start())+1; s=max(s,l) if m[l:z.start()].strip() or cls==nm or '~' in nm else s; s+=len(m[s:z.start()])-len(m[s:z.start()].lstrip()); o.append((s,z.start(1),i,e,e+1+q.end()))
    return o
ACC={'public':'public:','private':'private:','protected':'protected:'}
def access(t,cls,nm,acc,static,ostatic,selfsym):
    D_=decls(t,nm,cls)
    if not D_: return None
    s,ns_,i,e,z=D_[0]; m=mask(t)
    if m[z-1]=='{': z=close(m,z-1,'{','}')+1
    d=t[s:z]
    if static and not ostatic: d='static '+d
    if ostatic and not static: d=re.sub(r'\bstatic\s+','',d,count=1)
    c=cls_at(t,ns_); fr=''
    if acc!='public':
        q=dem.split(selfsym) if selfsym else None                                # the caller must be a friend
        if q and q['acc'] and q['q'][:-1]!=[cls]: fr='friend class %s; '%'::'.join(base(x) for x in q['q'][:-1]) if len(q['q'])==2 else ''
        elif q and not q['acc'] and not q['c'] and len(q['q'])==1 and q['args'] is not None and '<' not in q['q'][0]: fr='friend %s %s %s(%s); '%(cpp(q['ret']),q['cc'],q['q'][0],', '.join(cpp(x) for x in q['args']))
    back='public:' if acc!='public' else ''
    t=t[:s]+fr+(ACC[acc]+' ' if acc else '')+d+(' '+back if back else '')+t[z:]
    if fr.startswith('friend class '):
        k=fr[13:-2]
        if not re.search(r'\b(class|struct)\s+%s\b'%k,mask(t)[:c[2]]): t=t[:c[2]]+'class %s; '%k+t[c[2]:]
    return t
def declare(t,ty):
    """forward declarations for class names of the new type that the text does not have"""
    m=mask(t); add=[]
    for k,n in keys(ty):
        if '`' in n: continue
        q=n.split('::')
        if re.search(r'(?<!\w)%s(?!\w)'%q[-1],m): continue
        if k=='enum': add.append('enum %s;'%q[-1] if len(q)==1 else None); continue
        if len(q)==1: add.append('%s %s;'%(k,n))
        elif q[0][0]=='N' and len(q)==2: add.append('namespace %s { %s %s; }'%(q[0],k,q[1]))
        else: add.append(None)
    if None in add: return None
    if not add: return t
    z=[x for x in re.finditer(r'(?m)^[ \t]*#[^\n]*\n',m)]; i=z[-1].end() if z and not any(c[2]<z[-1].start() for c in classes(t)) else 0
    if i==0:
        i=0
        for l in re.finditer(r'(?m)^(//[^\n]*|\s*|#[^\n]*)\n',t):
            if l.start()!=i: break
            i=l.end()
    return t[:i]+'\n'.join(dict.fromkeys(add))+'\n'+t[i:]
def edit(t,old,new,selfsym,own,why):
    """one step nearer: list of candidate texts, best first"""
    o,n=dem.split(old),dem.split(new); C=[]
    if not o or not n: 
        return C
    oc,nc=o['q'][:-1],n['q'][:-1]; on,nn_=o['q'][-1],n['q'][-1]; cls=base(oc[-1]) if oc else ''
    if o['data'] or n['data']:
        if re.fullmatch(ID,on) and re.fullmatch(ID,nn_) and on!=nn_ and not o['c'] and len(oc)==len(nc): C.append(token(t,on,nn_))
        import onename3
        return onename3.forms(t,old,new,selfsym,own)+C
    mem=lambda z:bool(z['acc'])
    # 1. names: function, class, namespace
    u=t; ch=False
    if mem(o)==mem(n):
        if base(on)!=base(nn_) and re.fullmatch(ID,base(on)) and re.fullmatch(ID,base(nn_)) and ('<' in on)==('<' in nn_) and base(on)!=base(oc[-1] if oc else ''): u=token(u,base(on),base(nn_)); ch=True
        if oc!=nc and oc and nc and re.fullmatch(ID,oc[-1]) and re.fullmatch(ID,nc[-1]):
            if oc[-1]!=nc[-1]:
                known=[c for c in classes(u) if c[0]==nc[-1]]
                if not known: u=token(u,oc[-1],nc[-1]); ch=True
                else:                                                            # the right class stands there already: the declaration moves over
                    d=decls(u,on if not ch else nn_,oc[-1])
                    if len(d)==1 and mask(u)[d[0][4]-1]==';':
                        x=u[d[0][0]:d[0][4]]; v=u[:d[0][0]]+u[d[0][4]:]; k=[c for c in classes(v) if c[0]==nc[-1]]
                        if k: v=v[:k[0][4]]+'public: '+x+' '+v[k[0][4]:]; C.append(v)
            if oc[:-1]!=nc[:-1] and not oc[:-1] and all(re.fullmatch(ID,x) for x in nc[:-1]):
                v=wrapns(u,nc[-1],nc[:-1]); 
                if v: u=v; ch=True
        elif not mem(o) and not oc and nc and all(re.fullmatch(ID,x) for x in nc) and re.fullmatch(ID,base(nn_)) and ('<' in nn_)==('<' in on):
            v=wrapns(u,base(nn_) if ch or base(on)==base(nn_) else base(on),nc)
            if v: u=v; ch=True
        if ch: C.append(u)
    # 2. class / struct keys and type names in parameters
    A,B_=[o['ret']]+(o['args'] or []),[n['ret']]+(n['args'] or [])
    u=t; ch=False
    Z=list(zip(A,B_)) if len(A)==len(B_) else []
    if '<' in on+''.join(oc) and '<' in nn_+''.join(nc): Z.append((' '.join(oc+[on]),' '.join(nc+[nn_])))
    if Z:
        for a,b in Z:
            ka,kb=keys(a),keys(b)
            if a!=b and len(ka)==len(kb) and re.sub(r'\b(class|struct|enum) (\w+::)*\w+','T',a)==re.sub(r'\b(class|struct|enum) (\w+::)*\w+','T',b):
                for (k1,x),(k2,y) in zip(ka,kb):
                    if '`' in x+y:
                        if k1!=k2 and x.split('::')[-1]==y.split('::')[-1]: u=setkey(u,y.split('::')[-1],k2); ch=True
                        continue
                    x1,y1=x.split('::')[-1],y.split('::')[-1]
                    import onename2
                    if not all(onename2.isns(q) for q in y.split('::')[:-1]) and x!=y: continue
                    if x1!=y1 and re.fullmatch(ID,x1) and not re.search(r'\b(class|struct|enum)\s+%s\b'%y1,mask(u)): u=token(u,x1,y1); ch=True
                    elif x1!=y1: continue
                    if x.split('::')[:-1]!=y.split('::')[:-1] and not x.split('::')[:-1] and re.search(r'\b(class|struct)\s+%s\s*[;{:]'%y1,mask(u)):
                        v=wrapns(u,y1,y.split('::')[:-1]) if y.split('::')[0][0]=='N' or y.split('::')[0]=='std' else None
                        if v: u=v; ch=True
                    if k1!=k2 and k2!='enum' and k1!='enum': u=setkey(u,y1,k2); ch=True
    if ch: C.append(u)
    # 3. access, static
    if mem(o) and mem(n) and (o['acc'],o['st'])!=(n['acc'],n['st']) and re.fullmatch(ID,cls or ''):
        v=access(t,cls,on if on!=cls else cls,n['acc'],n['st'],o['st'],None if own else selfsym)
        if v: C.append(v)
    # 4. types of this one declaration
    if mem(o)==mem(n) and base(on)==base(nn_) and (A!=B_ or o['const']!=n['const']):
        u=declare(t,' '.join(B_)); v=retype(u,old,new,cls,base(on)) if u else None
        if v and v!=t: C.append(v)
    # 5. free function <-> member
    if not mem(o) and mem(n) and not n['st'] and not oc and re.fullmatch(ID,nn_) and all(re.fullmatch(ID,x) for x in nc) and not own:
        v=tomember(t,on,o,n)
        if v: C.append(v)
    if not mem(o) and mem(n) and n['st'] and not oc and re.fullmatch(ID,nn_) and len(nc)==1:
        v=tostatic(t,on,o,n)
        if v: C.append(v)
    import onename2
    try: C+=onename2.more(t,old,new,selfsym,own)
    except Exception as x: ERR.append((repr(x)[:120],old[:80],new[:80]))
    import onename3
    try:
        C=onename3.forms(t,old,new,selfsym,own)+C
    except Exception as x: ERR.append((repr(x)[:120],old[:80],new[:80]))
    return [c for c in C if c and c!=t]
ERR=[]; TRACE={}
def tostatic(t,on,o,n):
    d=decls(t,on,'')
    if len(d)!=1 or mask(t)[d[0][4]-1]!=';': return None
    s,ns_,i,e,z=d[0]; k=n['q'][-2]; x=t[s:z]; x=re.sub(r'^extern\s+("C"\s*)?','',x); y=x.replace(on,n['q'][-1],1); v=t[:s]+'\2'+t[z:]
    v=csub(r'(?<![\w.:>])%s\s*\('%on,lambda q:'%s::%s('%(k,n['q'][-1]),v)
    c=[q for q in classes(v) if q[0]==k]
    if c: v=v.replace('\2',''); c=[q for q in classes(v) if q[0]==k][0]; return v[:c[4]]+'public: static '+y+' '+v[c[4]:]
    return v.replace('\2','class %s { public: static %s };'%(k,y))
def tomember(t,on,o,n):
    """RET __fastcall f(C* self[, int edx][, args]) -> class C { public: RET m(args) }"""
    d=decls(t,on,'')
    if len(d)!=1 or mask(t)[d[0][4]-1]!=';' or not o['args']: return None
    s,ns_,i,e,z=d[0]; want=[] if n['args']==['void'] else n['args']; extra=len(o['args'])-1-len(want)
    if extra not in(0,1) or o['cc'] not in('__fastcall',): return None
    if len(want)>0 and extra==0 and o['cc']=='__fastcall': return None               # edx would be an argument
    ns=n['q'][:-2]; k=n['q'][-2]; full='::'.join(n['q'][:-1]); ps=[t[i+1:e][a:b] for a,b in tsplit(mask(t[i+1:e]))]
    dc='%s %s(%s)%s;'%(cpp(n['ret']),n['q'][-1],', '.join(cpp(w) for w in want),' const' if 'const' in n['const'] else '')
    if '(' in ''.join(want)+n['ret']: return None
    lab={'public':'public:','private':'private:','protected':'protected:'}[n['acc']]
    v=t[:s]+'\2'+t[z:]; m=mask(v); out=[]; q=0
    for y in re.finditer(r'(?<![\w.:>])%s\s*\('%on,m):
        a=y.end()-1; b=close(m,a)
        if b<0: return None
        ar=[v[a+1:b][x0:x1].strip() for x0,x1 in tsplit(m[a+1:b])]
        if len(ar)!=len(o['args']): return None
        th=ar[0]; out.append((y.start(),b+1,'reinterpret_cast<%s*>(%s)->%s(%s)'%(full,th,n['q'][-1],', '.join(ar[1+extra:]))))
    if not out: return None
    for a,b,x in reversed(out): v=v[:a]+x+v[b:]
    c=[q for q in classes(v) if q[0]==k]
    if c and not ns:
        v=v.replace('\2',''); c=[q for q in classes(v) if q[0]==k][0]; v=v[:c[4]]+lab+' '+dc+' public: '+v[c[4]:]
        return declare(v,n['ret']+' '+' '.join(want))
    if any(os.path.exists(W+'rebuild/include/%s/%s.h'%(p,'_'.join(ns+[k]))) for p in('engine','libpk')):
        v=v.replace('\2',''); inc='#include "engine/%s.h"\n'%'_'.join(ns+[k]); z=[x for x in re.finditer(r'(?m)^[ \t]*#[ \t]*include[^\n]*\n',mask(v))]; i=z[-1].end() if z else head0(v); return v[:i]+inc+v[i:]
    key=dem.dem(P_NEW[0]); r='class %s { public: %s };'%(k,dc) if n['acc']=='public' else 'class %s { public: %s };'%(k,dc)
    if ns: r='namespace '+' { namespace '.join(ns)+' { '+r+' }'*len(ns)
    u=declare(v,n['ret']+' '+' '.join(want)); return u.replace('\2',r) if u else None
P_NEW=['']; CUR=['','']
def head0(t):
    i=0
    for l in re.finditer(r'(?m)^(//[^\n]*|[ \t\r]*)\n',t):
        if l.start()!=i: break
        i=l.end()
    return i
def cast(t,err):
    """one cast out of the first message of the compiler"""
    for l in err.split(' // '):
        z=re.match(r'\S+?_([0-9a-f]{8})\.cpp\((\d+)\) : error C(\d+): (.*)',l) 
        if not z: continue
        ln=int(z[2])-1; L=t.split('\n')
        if ln>=len(L): continue
        q=re.search(r"'((?:[\w~<>, *]+::)*([\w~]+))(?:<.*>)?' : cannot convert parameter (\d+) from '(.*?)' to '(.*?)'",z[4])
        if z[3]=='2664' and q:
            nm,k,fr,to=q[2],int(q[3])-1,q[4],q[5]; off=sum(len(x)+1 for x in L[:ln]); m=mask(t)
            for y in list(re.finditer(r'(?<!\w)%s\s*\('%re.escape(nm),m[off:off+600])):
                a=off+y.end()-1; b=close(m,a); sp=tsplit(m[a+1:b]) if b>0 else []
                if k>=len(sp): continue
                x0,x1=a+1+sp[k][0],a+1+sp[k][1]; e=t[x0:x1].strip(); lead=' ' if t[x0:x0+1]==' ' else ''; to=re.sub(r'\b(class|struct|enum) ','',to).strip(); f0=re.sub(r'\b(class|struct|enum) ','',fr).strip()
                if 'cast<' in e: return None
                if to.endswith('&'):
                    b0=to[:-1].replace('const','').strip()
                    n='*'+(e if re.fullmatch(r'[\w.\->\[\]]+',e) else '(%s)'%e) if f0.rstrip('const ').endswith('*') and f0.replace('const','').replace('*','').strip()==b0 else 'reinterpret_cast<%s>(%s)'%(to,e) if not f0.endswith('*') else '*reinterpret_cast<%s*>(%s)'%(to[:-1].strip(),e)
                elif to.endswith('*'):
                    n=(e[1:].strip() if e.startswith('&') and False else 'reinterpret_cast<%s>(%s)'%(to,e)) if f0.endswith(('*',']')) or re.search(r'\*\s*(const|__w64)?$',f0) else ('&'+e if re.fullmatch(r'[\w.\->\[\]]+',e) and f0==to.replace('const','').replace('*','').strip() else 'reinterpret_cast<%s>(%s)'%(to,e) if f0 in('int','long','unsigned int','unsigned long','const int') else 'reinterpret_cast<%s>(&%s)'%(to,e))
                else: n='static_cast<%s>(%s)'%(to,e)
                return t[:x0]+lead+n+t[x1:]
        if z[3]=='2562':
            s=L[ln]; y=re.search(r'\breturn\b\s*',mask(s))
            if y: L[ln]=s[:y.start()]+s[y.end():]; return '\n'.join(L)
        q=re.search(r"'(=|return|initializing)' : cannot convert from '(.*?)' to '(.*?)'",z[4])
        if z[3]=='2440' and q and q[3].strip().endswith('*'):
            s=L[ln]; to=re.sub(r'\b(class|struct|enum) ','',q[3]).strip(); y=re.search(r'(return\s+|(?<![=!<>])=\s*)([^=;][^;]*);',mask(s))
            if y and 'cast<' not in y[2]: L[ln]=s[:y.start(2)]+('reinterpret_cast' if '*' in q[2] else 'reinterpret_cast')+'<%s>(%s)'%(to,s[y.start(2):y.end(2)])+s[y.end(2):]; return '\n'.join(L)
    return None
def run(rows,WANT,rounds=7,stage0=None,quiet=False):
    """-> {row: (grade, note, text)}"""
    H=head(rows); st={}; best={}; W0=T+'try'
    dem.load([s for x in WANT for s in BYT[x]]+list(WANT.values())+[P.get(a+'#self','') for a in rows])
    for a in rows:
        p=stage0+'/'+src(a) if stage0 and os.path.exists(stage0+'/'+src(a)) else W+src(a); t=text(p)
        st[a]=dict(T=[t],n=0,seen=set()); 
    tried={a:0 for a in rows}; live=set(rows)
    for rd_ in range(rounds*4):
        J={a:st[a]['T'][0] for a in live if st[a]['T']}
        if not J: break
        shutil.rmtree(W0,ignore_errors=True)
        for a,t in J.items():
            p=W0+'/'+src(a); os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(t)
        import onename3
        if onename3.NEED: shutil.copytree(HERE+'t/hdr/rebuild',W0+'/rebuild',dirs_exist_ok=True)
        N=new(W0,sorted(J)) if not quiet else new(W0,sorted(J)); R=evaluate(sorted(J),H,N,WANT); k=0
        for a,t in J.items():
            s=st[a]; s['T'].pop(0); s['seen'].add(hash(t)); s['n']+=1; h,n,r=H[a],N[a],R[a]
            g,w=grade(a,h,n,r,WANT) if n['secs'] else (0,'no object: '+n['err'][:300]); more=[]
            if g:
                nl=newlocal(a,t)
                if nl: g,w=3,'local class with a shared header: '+' '.join(nl)
            if g:
                if a not in best or g<best[a][0]: best[a]=(g,w,t)
                if g<3 and not (g==2 and os.environ.get('GRADE1')): live.discard(a); k+=1
                continue
            s.setdefault('tr',[]).append(w[:400]); sc=score(a,n,r); s.setdefault('best',(99,'',t)); 
            if sc<s['best'][0]: s['best']=(sc,w,t); 
            if n['err']=='cl hangs': s['T']=s['T'][:1]
            if n['secs'] is None:
                c=cast(t,n['err']); 
                if c: more=[c]
            elif r['own']=='equal' and sc<=s.get('floor',99):
                s['floor']=sc; me=r.get('self')
                if not r['selfok'] and a in WANT and me:
                    w1=leaf(t,WANT[a]); more+=[leaf(c,WANT[a]) for c in edit(t,me,WANT[a],me,True,'')] 
                for x,o in r['left']: P_NEW[0]=WANT[x]; more+=edit(t,o,WANT[x],WANT.get(a) or me,x==a,'')
            else: 
                if not s.get('w0'): s['w0']=w
            s['T']=[c for c in more if hash(c) not in s['seen']][:6]+s['T']
            if s['n']>=rounds*3: s['T']=[]
        live={a for a in live if st[a]['T']}
        print('round',rd_+1,'tried',len(J),'right',k,'all right',len(best),'live',len(live),flush=True)
    for a in rows:
        if a not in best: b=st[a].get('best',(0,'',st[a])); best[a]=(0,b[1],b[2]); TRACE[a]=[len(z['T']) for z in [st[a]]]+st[a].get('tr',[])
    return best
def score(a,n,r):
    if n['secs'] is None: return 98
    return len(r['left'])+(0 if r['selfok'] else 1) if r['own']=='equal' else 97
if __name__=='__main__':
    import faulthandler,signal; faulthandler.register(signal.SIGUSR1)
    import onename; sys.modules['__main__'].__dict__.update(onename.__dict__)
    import onename3
    if os.path.exists(HERE+'need.pkl'): (onename3.NEED.update(pickle.load(open(HERE+'need.pkl','rb'))),onename3.NEEDT.update(pickle.load(open(HERE+'needt.pkl','rb'))))
    rows=open(sys.argv[1]).read().split(); WANT=dict(l.rstrip('\n').split('\t')[:2] for l in open(sys.argv[2]) if l.strip()); O=sys.argv[3].rstrip('/')
    B1=run(rows,WANT,int(sys.argv[4]) if len(sys.argv)>4 else 7,os.environ.get('STAGE0')); os.makedirs(O,exist_ok=True)
    pickle.dump(TRACE,open(O+'/trace.pkl','wb'))
    with open(O+'/RESULT.tsv','w') as f:
        for a in rows:
            g,w,t=B1[a]; f.write('%s\t%d\t%s\t%s\n'%(a,g,src(a),w.replace('\n',' ')))
            p=(O if g else O+'/not_right')+'/'+src(a); os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(t)
    print(collections.Counter(x[0] for x in B1.values()),collections.Counter(x[0] for x in ERR).most_common(9))
