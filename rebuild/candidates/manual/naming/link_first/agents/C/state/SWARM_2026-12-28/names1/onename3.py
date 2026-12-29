"""onename3.py: the call form of the landed "callee-only rebind" (NF442, 228 rows at HEAD): the callee is declared once with its real name and signature in a class without layout
(or as a function template / a static), and the calls go to it through casts. The row's own local types stay as they are. Used where the other edits fail."""
import re
from onename import *
import onename as O
from onename2 import comps,isns,tparams,alltypes,predecl,place,closure,htext,prim,PEND,NEEDT
def ctype(ty): return cpp(ty).replace('__w64 ','').strip()
def isptr(a): return re.sub(r'(\s*const)+$','',a).endswith('*')
def conv(e,a,b,k):
    """argument e of type a as type b"""
    if a==b: return e
    B=ctype(b); w='(%s)'%e if not re.fullmatch(r'[\w.\->\[\]:]+(\([^()]*\))?',e) else e
    if a.endswith('&') and b.endswith('&'): return '(%s)%s'%(B,w)
    if b.endswith('&'): return '*(%s*)%s'%(B[:-1].strip(),w) if isptr(a) else '(%s)%s'%(B,w)
    if isptr(b): return '(%s)%s'%(B,w) if not a.endswith('&') else '(%s)&%s'%(B,w)
    if re.match(r'(class|struct) ',b): return '*(%s*)&%s'%(B,w)
    return '(%s)%s'%(B,w)
class _Z:
    def __init__(s,z,o): s.z=z; s.o=o
    def start(s): return s.z.start()+s.o
    def __getitem__(s,k): return s.z[k]
def tail(rx,m,k):
    o=max(0,k-300); w=m[o:k]; q=w.rstrip(); w=w[:len(q)+1] if '\\s*$' in rx else w
    z=re.search(rx,w); return _Z(z,o) if z else None
def objexpr(m,i):
    """start of the postfix expression that ends before i (i = place of '.' or '->')"""
    k=i
    while True:
        while k>0 and m[k-1].isspace(): k-=1
        if k>0 and m[k-1] in ')]':
            d=0;j=k-1
            while j>=0:
                if m[j] in ')]': d+=1
                elif m[j] in '([':
                    d-=1
                    if d==0: break
                j-=1
            if j<0: return None
            k=j; z=tail(r'[A-Za-z_]\w*\s*$',m,k)
            if z and z[0].strip() not in('return','if','while'): k=z.start()
            else:
                if z is None and tail(r'cast<[^;{}()]*>\s*$',m,k): k=tail(r'\w+_cast\s*<[^;{}()]*>\s*$',m,k).start()
                elif k>0 and m[max(0,k-200):k].rstrip().endswith('>'): return None
                p=m[:k].rstrip()
                return k
        else:
            z=tail(r'[A-Za-z_]\w*$',m,k)
            if not z: return None
            k=z.start()
        p=m[:k].rstrip()
        if p.endswith('->'): k=len(p)-2
        elif p.endswith('.'): k=len(p)-1
        elif p.endswith('::'): k=len(p)-2
        else: return k
NEED={}   # new symbol -> (header, switch): declarations the shared headers do not have yet (hneed.py)
def item(t,i):
    """start of the file-scope item that holds place i, and the namespaces round it"""
    m=mask(t); st=[]; k=0; s0=0; last=0
    while k<i:
        c=m[k]
        if c=='{':
            z=re.search(r'\bnamespace\s+(%s)?\s*$'%ID,m[last:k])
            st.append(z[1] if z else None)
            if z: last=k+1
        elif c=='}':
            if st: x=st.pop()
            if not [q for q in st if q is None]: last=k+1
        elif c==';' and None not in st: last=k+1
        elif c=='\n' and None not in st and m[last:k].lstrip().startswith('#'): last=k+1
        k+=1
    ns=[]
    for q in st:
        if q is None: break
        ns.append(q)
    while last<len(m) and m[last].isspace(): last+=1
    return min(last,i),ns
def putnear(t,i,lines):
    s,ns=item(t,i); l=t.rfind('\n',0,s)+1
    x='\n'.join(lines)+'\n'
    if ns: x='}'*len(ns)+'\n'+x+' '.join('namespace %s {'%q for q in ns)+'\n'
    return t[:s]+('' if s==l else '\n')+x+t[s:]
SKIP=[False]
def switch(t,new):
    if SKIP[0]: return t
    return switch_(t,new)
DEFS=[False]
def addsw(t,h,sw,defs):
    if re.search(r'#\s*define\s+%s\b'%sw,t): return t
    seen=h in INCRE.findall(t) or h in reachset(t)
    D_=[sw]+[x for x in defs if (not seen or DEFS[0]) and not re.search(r'#\s*define\s+%s\b'%x,t)]
    z=re.search(r'(?m)^[ \t]*#[ \t]*include',mask(t)); i=z.start() if z else head0(t); x=''.join('#define %s\n'%q for q in D_)
    v=t[:i]+x+t[i:]; i+=len(x)
    return v if seen else v[:i]+'#include "%s"\n'%h+v[i:]
def switch_(t,new):
    """the switch of the header declaration, in front of the first include"""
    if new not in NEED: return t
    q=NEED[new]; return addsw(t,q[0],q[1],q[3])
def reachset(t):
    S=set(); st=[h for h in INCRE.findall(t)]
    while st:
        x=st.pop()
        if x in S: continue
        S.add(x); p,h=htext(x)
        if p:
            for i in INCRE.findall(h):
                for c in(os.path.normpath(os.path.dirname(x)+'/'+i),i):
                    if os.path.isfile(W+'rebuild/include/'+c): st.append(c); break
    return S
def unshadow(t,new):
    """a local class that is no template but has the name of a template (or std class) the new name needs: it gets _Row behind its name"""
    L=set()
    def walk(ty):
        for k,q in alltypes(ty):
            C=comps(q)
            if C[-1][1] is not None: L.add(C[-1][0])
    n=dem.split(new); walk(n['ret']+' '+' '.join(n['args'] or [])+' '+' '.join('class '+x for x in ['::'.join(n['q'][:-1])] if '<' in x)); m=mask(t)
    for z in re.findall(r'<(.*)>',n['q'][-1]): walk(z)
    for c in classes(t):
        if c[0] in L and not re.search(r'template\s*<[^;{}()]*>\s*$',m[max(0,c[2]-300):c[2]]) and not re.match(r'(class|struct)\s+%s\s*<'%c[0],m[c[2]:c[3]]): t=token(t,c[0],c[0]+'_Row')
    return t
def friend(selfsym,n):
    q=dem.split(selfsym) if selfsym else None
    if not q: return ''
    if q['acc'] and len(q['q'])==2 and re.fullmatch(ID,q['q'][0]): return 'friend class %s; '%q['q'][0] if len(n['q'])<2 or q['q'][0]!=n['q'][-2] else ''
    if q['acc'] and len(q['q'])==3 and isns(q['q'][0]) and re.fullmatch(ID,q['q'][1]): return 'friend class %s; '%'::'.join(q['q'][:2])
    return ''
def callform(t,old,new,selfsym,own,opt=0,near=0):
    """opt 0: as is; 1: a free function's second argument (edx) is no argument of the member"""
    if own: return None
    o,n=dem.split(old),dem.split(new)
    if not o or not n or o['data'] or n['data'] or n['args'] is None: return None
    mem=lambda z:bool(z['acc']); on,nn_=o['q'][-1],n['q'][-1]; oc,nc=o['q'][:-1],n['q'][:-1]; thisO=mem(o) and not o['st']; thisN=mem(n) and not n['st']
    ctorO=oc and base(on)==base(oc[-1]); ctorN=nc and base(nn_)==base(nc[-1])
    if ctorO or ctorN or '`' in on+nn_ or 'operator' in on+nn_ or not re.fullmatch(r'~?'+ID,base(on)) : return None
    if '~' in on and '~' not in nn_: pass
    OA=[] if not o['args'] or o['args']==['void'] else o['args']; NA=[] if n['args']==['void'] else n['args']
    if any('(' in x for x in NA+[n['ret']]): return None
    u_=unshadow(t,new); ren=u_!=t; t=u_
    m=mask(t); f=base(on); D_=decls(t,on,base(oc[-1]) if oc else '') if '<' not in on else decls(t,f,base(oc[-1]) if oc else '')
    if not D_ or any(m[d[4]-1]!=';' for d in D_): return None
    S=[]
    for y in re.finditer(r'(?<![\w~])%s\s*(<[^;(){}]*>)?\s*\('%re.escape(f),m):
        if any(d[0]<=y.start()<d[4] for d in D_): continue
        a=y.end()-1; b=close(m,a); p=m[:y.start()].rstrip(); 
        if b<0 or p.endswith('::'): return None
        ar=[t[a+1:b][x0:x1].strip() for x0,x1 in tsplit(m[a+1:b])]
        if len(ar)!=len(OA): 
            if thisO: continue
            return None
        if thisO:
            if p.endswith(('->','.')):
                i=len(p)-(2 if p.endswith('->') else 1); s=objexpr(m,i)
                if s is None: return None
                e=t[s:i].strip(); e=e if p.endswith('->') else ('&'+e if re.fullmatch(r'[\w.\->\[\]:]+',e) else '&(%s)'%e)
            else: s=y.start(); e='this'
        else:
            if p.endswith(('->','.')): return None
            s=y.start(); e=None
        S.append((s,b+1,e,ar))
    if not S: return None
    cn='::'.join(nc); R=[]
    for s,b,e,ar in S:
        A=list(zip(ar,OA)); th=e
        if thisN and not thisO:
            if not A: return None
            th=A.pop(0)[0]
            if opt==1:
                if len(A)<1: return None
                A.pop(0)
        if thisO and not thisN: A.insert(0,(e,'void *'))
        if len(A)!=len(NA): return None
        args=', '.join(conv(x,a,w,0) for (x,a),w in zip(A,NA))
        if thisN: c='((%s*)%s)->%s(%s)'%(cpp(cn),th if re.fullmatch(r'\w+',th) else '(%s)'%th,cpp(nn_) if '<' not in nn_ or nn_[0]=='~' else cpp(nn_),args)
        else: c=('%s::'%cpp(cn) if cn else '')+cpp(nn_)+'(%s)'%args
        rt,ra=n['ret'],o['ret']
        if ra!=rt and ra!='void' and ra:
            if rt=='void': return None
            if rt.endswith('&') and ra.endswith('&'): c='(%s)%s'%(ctype(ra),c)
            elif ra.endswith('&'): c='*(%s*)%s'%(ctype(ra)[:-1].strip(),c)
            elif rt.endswith('&') and isptr(ra): c='(%s)&%s'%(ctype(ra),c)
            elif re.match(r'(class|struct) ',ra) and not isptr(ra): return None
            else: c='(%s)%s'%(ctype(ra),c)
            c='(%s)'%c
        R.append((s,b,c))
    if any(R[i][1]>R[i+1][0] for i in range(len(R)-1)): return None                # nested calls: by hand
    first=min(q[0] for q in R)
    for d in D_: R.append((d[0],d[4],'\7' if False else ''))
    v=t[:first]+t[first:]
    first-=sum(d[4]-d[0] for d in D_ if d[4]<=first)
    for s,b,c in sorted(R,reverse=True): v=v[:s]+c+v[b:]
    # the declaration
    ty=n['ret']+' '+' '.join(NA+([cn] if False else [])); cl=closure(v); C_=comps(cn) if cn else []; Z=comps(nn_)[0] if '<' in nn_ else (nn_,None)
    targ_t=[]
    for _,a in C_+[Z]: targ_t+=a or []
    full=ty+' '+' '.join(targ_t)
    byval=[re.match(r'(class|struct) (.*)$',x) for x in NA]; byval=[(q[1],q[2]) for q in byval if q and not x_ptr(q[2])]
    p=predecl(v,full,()); 
    if p is None: return None
    inc,add=p
    for k,q in byval:                                                                # a comparator by value: one byte
        qb,qa=comps(q)[-1]; ns=[x for x,_ in comps(q)[:-1]]
        if (cl.spec(qb) if qa is not None else cl.body(qb)): continue
        if not all(isns(x) for x in ns): return None
        d='%s%s %s { public: unsigned char Reverse; };'%('template <> ' if qa is not None else '',k,cpp(qb+('<'+', '.join(qa)+'>' if qa is not None else '')))
        for x in reversed(ns): d='namespace %s { %s }'%(x,d)
        add.append(d)
    sig='%s%s %s%s(%s)%s;'%('static ' if mem(n) and n['st'] else '',cpp(n['ret']),'' if thisN else n['cc']+' ',cpp(base(nn_)),', '.join(cpp(x) for x in NA),' const' if 'const' in n['const'] else '')
    if nn_[0]=='~': sig='~%s();'%base(nc[-1])
    if Z[1] is not None: sig='template <%s> '%tparams(Z[1])+sig
    if cn:
        b,a=C_[-1]; ns=[x for x,_ in C_[:-1]]
        if mem(n):
            if any(x[1] for x in C_[:-1]): return None
            lc=[c for c in classes(v) if c[0]==b and not cls_at(v,c[2])] if a is None else []
            if lc:
                c=lc[0]; f0=friend(selfsym,n) if n['acc']!='public' else ''
                v=v[:c[4]]+' %s%s %s public: '%(f0,ACC[n['acc']],sig)+v[c[4]:]; return place(v,inc,add)
            if cl.body(b) and (a is None or b not in('vector','list','_List_base','_Rb_tree','map','set','deque') and not cl.spec(b)):
                return switch(place(v,inc,add),new) if new in NEED or cl.func(base(nn_)) else None
            if new in NEED: return switch(place(v,inc,add),new)
            fr=''
            if n['acc']!='public':
                q=dem.split(selfsym) if selfsym else None
                if q and q['acc'] and len(q['q'])==2 and re.fullmatch(ID,q['q'][0]): fr='friend class %s; '%q['q'][0]
                elif q and q['acc'] and len(q['q'])==3 and isns(q['q'][0]) and re.fullmatch(ID,q['q'][1]) and not a: fr='friend class %s; '%'::'.join(q['q'][:2])
                elif q and not q['acc']: fr=''
            nest=[x for x in ns if not isns(x)]; ns=[x for x in ns if isns(x)]
            if nest:
                if a is not None or cl.body(nest[0]): return None
            key='struct' if re.search(r'struct %s(?![\w])'%re.escape(cn),dem.dem(new)) else 'class'
            if a is not None and prim(v,b):
                d='template <%s> %s %s;'%(tparams(a),key,b)
                for x in reversed(ns): d='namespace %s { %s }'%(x,d)
                add.append(d)
            d='%s%s %s { %s%s %s };'%('template <> ' if a is not None else '',key,cpp(b+('<'+', '.join(a)+'>' if a is not None else '')),fr,ACC[n['acc']],sig)
            for x in reversed(nest): d='class %s { public: %s };'%(x,d)
        else: ns=nc; d=sig
        for x in reversed(ns): d='namespace %s { %s }'%(x,d)
    else: d=sig
    add=[x for x in add if x]+['// The callee with its own name, declared without a layout; the calls below go to it through casts.',d]
    return putnear(place(v,inc,[]),first+len(place(v,inc,[]))-len(v),add) if near else place(v,inc,add)
def x_ptr(x): return x.rstrip().endswith(('*','&','const')) or '*' in re.sub(r'<.*>','',x)

def ownform(t,old,new):
    """the row's own function gets its real name and signature; its body goes on with its own types through one line per changed parameter"""
    o,n=dem.split(old),dem.split(new)
    if not o or not n or o['data'] or n['data'] or n['args'] is None: return None
    mem=lambda z:bool(z['acc']); on,nn_=o['q'][-1],n['q'][-1]; oc,nc=o['q'][:-1],n['q'][:-1]
    if re.search(r"`|operator|~",on+nn_) or (oc and base(on)==base(oc[-1])) or (nc and base(nn_)==base(nc[-1])): return None
    thisO=mem(o) and not o['st']; thisN=mem(n) and not n['st']; m=mask(t); f=base(on); cls=base(oc[-1]) if oc else ''
    if thisO and not thisN: return None
    t=unshadow(t,new); m=mask(t)
    OA=[] if not o['args'] or o['args']==['void'] else o['args']; NA=[] if n['args']==['void'] else n['args']
    if any('(' in x for x in NA+[n['ret']]): return None
    df=[d for d in (decls(t,f,'')+(decls2(t,cls,f) if cls else [])) if m[d[4]-1]=='{']; dc=[d for d in decls(t,f,cls)+(decls(t,f,'') if cls else []) if m[d[4]-1]==';']
    if len(df)!=1: return None
    if [d for d in decls(t,f,cls) if cls and m[d[4]-1]=='{']: return None
    s,ns_,i,e,z=df[0]; pr=[t[i+1:e][a:b] for a,b in tsplit(m[i+1:e])]
    if len(pr)==1 and pr[0].strip()=='void': pr=[]
    if len(pr)!=len(OA): return None
    pre=[]; ps=[]; hd=m[max(0,s-400):s]; tz=re.search(r'template\s*<([^;{}()]*)>\s*$',hd); hs=t[s:ns_]; tq=re.match(r'\s*template\s*<([^;{}()]*?)>\s*(?=[\w:])',mask(hs))
    if '<' in on:
        z_=tz or tq
        if not z_: return None
        pn=[re.sub(r'=.*','',x).split()[-1].strip('*&') for x in z_[1].split(',')]; pa=comps(on)[0][1]
        if len(pn)!=len(pa): return None
        if tz: s-=len(hd)-tz.start()
        pr=[(cpp(a)+' '+(re.search(r'(%s)\s*$'%ID,h) or ['',''])[1] if re.search(r'[\s*&]%s\s*$'%ID,h.strip()) else cpp(a)) for h,a in zip(pr,OA)]
        pre=['typedef %s %s;'%(cpp(a),q) if not re.fullmatch(r'-?\d+',a) else 'enum { %s = %s };'%(q,a) for q,a in zip(pn,pa)]
        ins=[(z.start(),z.end()) for z in re.finditer(r'(?m)^[ \t]*template\s+(?!<)[^;{}]*?\b%s\s*(<[^;{}]*?>)?\s*\([^;{}]*\)\s*;'%f,m)]
        dc=[d for d in dc if not any(a<=d[0]<b for a,b in ins)]+[(a,0,0,0,b) for a,b in ins]
    P_=list(zip(pr,OA))
    def nm(h):
        q=re.match(r'^(.*?[\s*&>])(%s)\s*$'%ID,h.strip(),re.S); return (q[1].strip(),q[2]) if q and q[2] not in('int','long','char','short','float','double','bool','unsigned','const') else (h.strip(),'')
    if thisN and not thisO:
        if not P_: return None
        ty,v=nm(P_.pop(0)[0])
        if v: pre.append('%s %s = (%s)this;'%(ty,v,ty))
        if len(P_)==len(NA)+1:
            ty,v=nm(P_.pop(0)[0])
            if v and re.search(r'(?<!\w)%s(?!\w)'%v,m[z:close(m,z-1,'{','}')]): return None
    if len(P_)!=len(NA): return None
    for k,((h,a),w) in enumerate(zip(P_,NA)):
        ty,v=nm(h)
        if a==w or not v: ps.append((cpp(w) if a!=w else ty)+(' '+v if v else '')); continue
        x=v+'_'; ps.append(cpp(w)+' '+x)
        if ty.endswith('&'): pre.append('%s %s = (%s)%s;'%(ty,v,ty,x if w.endswith('&') else '*(%s*)%s'%(ty[:-1].strip(),x)))
        elif w.endswith('&'): pre.append('%s %s = (%s)&%s;'%(ty,v,ty,x) if isptr(a) else '%s %s = *(%s*)&%s;'%(ty,v,ty,x))
        else: pre.append('%s %s = (%s)%s;'%(ty,v,ty,x))
    be=close(m,z-1,'{','}'); body=t[z:be]; rn=n['ret']
    if o['ret']!=rn:
        if rn=='void': body=csub(r'\breturn\b\s*([^;]+);',lambda q:'{ '+q[1]+'; return; }',body)
        elif o['ret']=='void': return None
        else:
            mb=mask(body); 
            body=csub(r'\breturn\b\s*([^;]+);',lambda q:'return (%s)(%s);'%(cpp(rn),q[1]) if not rn.endswith('&') else 'return *(%s*)%s(%s);'%(cpp(rn)[:-1].strip(),'' if isptr(o['ret']) else '&',q[1]),body)
    cn='::'.join(nc); C_=comps(cn) if cn else []; Z=comps(nn_)[0] if '<' in nn_ else (nn_,None)
    if thisO and oc!=nc:                                                           # the body's own class is another one
        k=[c for c in classes(t) if c[0]==cls]
        mt=mask(body); 
        if 'this' in re.findall(r'\w+',mt): body=token(body,'this','self_')
        mem_=set(re.findall(r'(?<![\w.])(%s)\s*(?:\[[^\]]*\]\s*)*[;(,]'%ID,' '.join(m[c[3]:c[4]] for c in k)))
        def pf(q):
            p=mask(body)[:q.start()].rstrip()
            return q[0] if p.endswith(('.','->','::')) else 'self_->'+q[0]
        if mem_: body=csub(r'(?<!\w)(%s)(?!\w)'%'|'.join(sorted(mem_,key=len,reverse=True)),pf,body)
        if 'self_' in body: pre.insert(0,'%s* self_ = (%s*)this;'%('const '+cpp('::'.join(oc)) if 'const' in n['const'] else cpp('::'.join(oc)),'const '+cpp('::'.join(oc)) if 'const' in n['const'] else cpp('::'.join(oc))))
    body=''.join('\n    '+x for x in pre)+body
    cq=' const' if 'const' in n['const'] else ''; cc='' if thisN else n['cc']+' '; fn=cpp(base(nn_)) if Z[1] is None else cpp(nn_)
    full=('%s::'%cpp(cn) if cn else '')+fn
    df_='%s %s%s(%s)%s\n{'%(cpp(rn),cc,full,', '.join(ps),cq)
    v=t[:s]+'\6'+df_+body+t[be:]
    k_=len(v)-len(t)
    for d in sorted(dc,reverse=True):
        if d[4]>s:
            if '<' in on and v[d[0]+k_:].lstrip().startswith('template'): v=v[:d[0]+k_]+v[d[4]+k_:]; continue
            return None
        same=cls and nc and cls==base(nc[-1]) and '<' not in nc[-1]
        v=v[:d[0]]+((ACC[n['acc']]+' ' if n['acc']!='public' else '')+'%s%s %s(%s)%s;'%('static ' if n['st'] else '',cpp(rn),cpp(base(nn_)),', '.join(cpp(x) for x in NA),cq)+(' public:' if n['acc']!='public' else '') if same else '')+v[d[4]:]
    cl=closure(v); targ=[]
    for _,a in C_+[Z]: targ+=a or []
    p=predecl(v,rn+' '+' '.join(NA+targ),())
    if p is None: return None
    inc,add=p; sig='%s%s %s%s(%s)%s;'%('static ' if mem(n) and n['st'] else '',cpp(rn),cc,cpp(base(nn_)),', '.join(cpp(x) for x in NA),cq)
    if Z[1] is not None:
        sig='template <%s> '%tparams(Z[1])+sig
        v=v.replace('\6','\6template <> ')
    known=False; d=None
    if mem(n):
        b,a=C_[-1]; ns=[x for x,_ in C_[:-1]]
        if any(x[1] for x in C_[:-1]): return None
        vis=cl.body(b); lc=[c for c in classes(v) if c[0]==b and not cls_at(v,c[2])] if a is None else []
        if lc and not (cls and cls==b):
            c=lc[0]; v=v[:c[4]]+' %s %s public: '%(ACC[n['acc']],sig)+v[c[4]:]; known='local'
        elif new in NEED or (vis and a is None): known=True
        else:
            nest=[x for x in ns if not isns(x)]; ns=[x for x in ns if isns(x)]
            if nest and (a is not None or cl.body(nest[0])): return None
            key='struct' if re.search(r'struct %s(?![\w])'%re.escape(cn),dem.dem(new)) else 'class'
            if a is not None and prim(v,b):
                q='template <%s> %s %s;'%(tparams(a),key,b)
                for x in reversed(ns): q='namespace %s { %s }'%(x,q)
                add.append(q)
            d='%s%s %s { %s %s };'%('template <> ' if a is not None else '',key,cpp(b+('<'+', '.join(a)+'>' if a is not None else '')),ACC[n['acc']],sig)
            for x in reversed(nest): d='class %s { public: %s };'%(x,d)
            for x in reversed(ns): d='namespace %s { %s }'%(x,d)
    elif Z[1] is not None or nc:
        d=sig
        for x in reversed(nc): d='namespace %s { %s }'%(x,d)
    if d: add=add+[d]
    v=place(v,inc,[]); i=v.index('\6'); s_,ns=item(v,i)
    if ns and (cn or Z[1] is not None):                                            # the definition stands in a namespace block: leave it for its own name
        k=[x for x in nc]
        if k[:len(ns)]!=ns: return None
        if d: return None
    v=putnear(v,i,add) if add else v; v=v.replace('\6','')
    return switch(leaf(v,new),new) if known is True else leaf(v,new)
def dataform(t,old,new,selfsym):
    """a variable gets its real name and type; its uses go on with the present type"""
    o,n=dem.dem(old),dem.dem(new); a=re.match(r'^(?:(public|protected|private): )?(static )?(.*?)([\w:`\']+)$',o); b=re.match(r'^(?:(public|protected|private): )?(static )?(.*?)([\w:`\']+)$',n)
    if old[:1]=='_' and old[:2]!='_$': a=['','','','',old[1:]]
    if new[:1]=='_' and new[:2]!='_$': b=['','','','',new[1:]]
    if not a or not b or '`' in a[4]+b[4] or '(' in b[3]+a[3]: return None
    on=a[4].split('::'); nn_=b[4].split('::'); m=mask(t); D_=[]
    for z in re.finditer(r'(?<![\w])(extern\s+("C"\s*)?|static\s+)([^;{}()=]*?[\s*&])%s\s*(\[[^\]]*\])*\s*;'%on[-1],m):
        k=cls_at(t,z.start())
        if (k[0] if k else '')==(on[-2] if len(on)>1 and not isns(on[-2]) else ''): D_.append(z)
    if len(D_)!=1: return None
    z=D_[0]; ty=t[z.start(3):z.end(3)].strip(); arr=z[4]; dcl='extern "C" ' if new[:1]=='_' else 'extern '
    nt=cpp(b[3].strip()) if b[3] else re.sub(r'^const\b','const',ty)
    v=t[:z.start()]+t[z.end():]; same=nt.replace(' ','')==ty.replace(' ','') or not b[3]
    full='::'.join(nn_); use='::'.join(nn_) if same else '(*(%s*)&%s)'%(ty,full) if not arr else '((%s*)&%s)'%(ty,full)
    if ty.endswith('const') and False: return None
    q=r'(?<![\w])(?:%s\s*::\s*)?%s(?!\w)'%('::'.join(on[:-1]) or '\\b\\B',on[-1]) if len(on)>1 else r'(?<![\w])%s(?!\w)'%on[-1]
    v=csub(q,lambda y:use,v)
    if same and arr: nt_=nt; suf=arr
    else: suf='' if not (same and arr) else arr
    ns=[x for x in nn_[:-1] if isns(x)]; cl=[x for x in nn_[:-1] if not isns(x)]
    if len(cl)>1: return None
    p=predecl(v,b[3] or '',())
    if p is None: return None
    if cl:
        if closure(v).body(cl[0]): return place(v,*p) if closure(v).var(nn_[-1]) else None
        fr=''
        if b[1]!='public' and selfsym:
            w=dem.split(selfsym)
            if w and w['acc'] and len(w['q'])==2 and re.fullmatch(ID,w['q'][0]): fr='friend class %s; '%w['q'][0]
        d='class %s { %s%s: static %s %s%s; };'%(cl[0],fr,b[1] or 'public',nt,nn_[-1],suf)
    else: d='%s%s %s%s;'%(dcl,nt,nn_[-1],suf)
    for x in reversed(ns): d='namespace %s { %s }'%(x,d)
    inc,add=p; w=place(v,inc,add); i=z.start()+len(w)-len(v); return w[:i]+d+w[i:]
def forms(t,old,new,selfsym,own):
    if new in NEED and len(NEED[new])>2 and NEED[new][2]:
        SKIP[0]=True; a=forms_(t,old,new,selfsym,own); SKIP[0]=False; return a+[x for x in forms_(t,old,new,selfsym,own) if x not in a]
    return forms_(t,old,new,selfsym,own)
def forms_(t,old,new,selfsym,own):
    o,n=dem.split(old),dem.split(new)
    if not o or not n: return []
    if o['data'] or n['data']:
        try: x=dataform(t,old,new,selfsym)
        except Exception as q: O.ERR.append(('data '+repr(q)[:110],old[:80],new[:80])); x=None
        return [x] if x else []
    def fin(fn,*a):
        PEND.clear(); x=fn(*a)
        if x:
            for q in list(PEND): x=addsw(x,*NEEDT[q])
        return x
    if own: return [x for x in [fin(ownform,t,old,new)] if x]
    z=[fin(callform,t,old,new,selfsym,own,k,nr) for nr in(0,1) for k in((0,1) if o['cc']=='__fastcall' and n['cc']=='__thiscall' else (0,))]
    return [x for x in z if x]
