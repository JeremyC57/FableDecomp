#!/usr/bin/env python3
"""rowfix.py: turns the row-local stand-in class models behind a wrong class table into retail's declarations, tries it with ct.py and keeps it only
when (1) it compiles, (2) every wrong table of the row is right and none became wrong, (3) the row's own function compiles to the same instructions
at the same offsets (clang /O2), callee names apart. fix(addr) -> dict(ok, text, why, notes, renames)"""
import srcfix,re,os,sys,pickle,collections,itertools
import ct,sites,edit,need,virt,clp
from diag import T,tr,real,tcls,bnames,look
from htest import judge
S=os.environ['S']; W=S+'/wt_gen/'; R=S+'/research/RS2/work/'; OV=[R+'ov']
V=virt.V(); RC=pickle.load(open(R+'recipes.pkl','rb'))
TRIV={'CBaseClass','CBaseClassNonCopyable','CBase'}
DB=pickle.load(open(R+'db.pkl','rb')); LAND=set(DB['self'].values()); NAMES=set().union(*V.names.values())
EM=collections.defaultdict(dict)
for t,x in T.items():
    for o in x['emit']: EM[o][t]=x['verdict'][o][0]
sh=lambda q:q.split('::')[-1]
def bases(c):
    r=V.rec(c); return [b for b,_ in r[0] if b not in TRIV] if r else []
class Row:
    def __init__(s,o):
        s.seen={}; s.o=o; s.src=open(ct.path(o),encoding='utf-8',errors='surrogateescape',newline='').read(); s.crlf='\r\n' in s.src; s.src=s.src.replace('\r\n','\n')
        s.leaf=DB['self'].get(o); s.e0,_,_=ct.row(o,src=s.src)
        for x,y in srcfix.REN.get(o,()): s.src=re.sub(r'\b'+x+r'\b',y,s.src)
        s.ds={}                                               # model class (qualified) -> PDB class
        for t,vd in EM[o].items():
            rt=real.get(t,(None,))[0]
            if vd!='right' and rt and tcls(t): k=tcls(t).replace('`anon`::',''); k=dict(srcfix.REN.get(o,())).get(k,k); s.ds[k]=(virt.tcls(rt),t)
    def defs(s,t):
        D=sites.defs(sites.pp(s.o,inc=OV,src=t)); return {k.replace('`anon`::',''):v for k,v in D.items()}
def cut(text,cls,line=None):
    f=edit.find(text,cls,line)
    if not f: return text
    a,o,e=f; q=text.find(';',e)+1; m=re.match(r'[ \t]*(//[^\n]*)?\n',text[q:]); q+=m.end() if m else 0
    st=text.rfind('\n',0,a)+1
    if text[st:a].strip() and not re.match(r'\s*template\s*<[^>]*>\s*$',text[st:a]): st=a
    m=re.search(r'\n?([ \t]*template\s*<[^\n]*>[ \t]*(//[^\n]*)?\n)$',text[:st])
    if m: st=m.start(1)
    # comment block straight above belongs to it
    L=text[:st].split('\n')
    k=len(L)-1
    while k>0 and re.match(r'\s*//',L[k-1]) and k>1 and not re.match(r'// (Leaf|Retail|Name|Fable)',L[k-1].strip()): k-=1
    if k and k<4: k=len(L)-1                                  # never the file head
    if text[:len('\n'.join(L[:k]))].strip()=='' : k=len(L)-1
    return text[:st]+text[q:]
def setbases(text,cls,bl,line=None):
    a,o,e=edit.find(text,cls,line); h=text[a:o]; s=edit.strip(h); k=re.search(r'(?<!:):(?!:)',s)
    h2=(h[:k.start()] if k else h).rstrip()+(' : '+', '.join('public '+b for b in bl) if bl else '')+' '
    return text[:a]+h2+text[o:]
def macros(B):
    """opt-in macros of the shared header(s) of B: {declared name: [macro lists]}"""
    out=collections.defaultdict(list); l,h=RC.get(B,(None,None))
    if not l: return out
    p=R+'ov/'+h; p=p if os.path.exists(p) else W+'rebuild/include/'+h
    t=open(p,errors='replace').read()
    for a,o,e in edit.finds(t,B):
        s,it=edit.items(t,o,e)
        for x in it:
            if x[0]!='member' or not x[3]: continue
            n=edit.fname(s[x[1]:x[2]]) or (re.search(r'(\w+)\s*(\[[^\]]*\])?\s*;',s[x[1]:x[2]]) or [None,None])[1] 
            m=re.findall(r'\bstatic\b.*?(\w+)\s*\(',s[x[1]:x[2]]); n=n or (m[0] if m else None)
            ms=[z for c in x[3] for z in re.findall(r'(?<!!)defined\((\w+)\)',c)]
            if n and ms: out[n].append(ms)
    return out
MC={}
def allbases(c):
    out=[]
    for b in bases(c): out+=[b]+allbases(b)
    return out
def sig(s,name):
    h=s.split('{')[0]; m=re.search(r'\(',h)
    if not m: return None
    d=0; j=len(h)
    for i in range(m.start(),len(h)):
        d+=h[i]=='('; d-=h[i]==')'
        if d==0: j=i; break
    out=[]
    for a in edit.split(h[m.end():j]):
        a=re.sub(r'\b(const|class|struct|enum)\b','',a.split('=')[0]); w=re.findall(r'[A-Za-z_]\w*',a)
        if w and w!=['void']: out.append(w[0] if w[0] not in('unsigned','signed') else ' '.join(w[:2]))
    return (name,tuple(z.split('::')[-1] for z in out))
def hdecl(B):
    l,h=RC[B]; p=R+'ov/'+h; p=p if os.path.exists(p) else W+'rebuild/include/'+h; t=open(p,errors='replace').read(); out=[]
    for a,o,e in edit.finds(t,B):
        s,it=edit.items(t,o,e)
        for x in it:
            if x[0]!='member': continue
            z=re.sub(r'^\s*static\b','',s[x[1]:x[2]]); n=edit.fname(z)
            if n: out.append((sig(z,n),x[3],a))
    return out
HD={}
HADD=collections.defaultdict(set)
def wantmacros(body,B,model):
    if not RC.get(B,(None,))[0]: return []
    if B not in HD: HD[B]=hdecl(B)
    s,it=edit.items(body,0,len(body)-1); out=[]
    for x in it:
        if x[0]!='member': continue
        z=re.sub(r'^\s*static\b','',s[x[1]:x[2]]); n=edit.fname(z)
        if not n: continue
        if n==model: n=sh(B)
        g=sig(z,n)
        if g: g=(g[0],tuple(sh(B) if k==model else k for k in g[1]))
        c=[y for y in HD[B] if y[0]==g]
        if not c:
            for m in (V.P.cls(B) or [0,[]])[1]:
                if m['prop'] in('','static') and not m['artificial'] and m['name']==n and sig(m['text']+';',n)==g: HADD[B].add((m['access'],m['prop'],m['text']))
            continue
        one={}; [one.setdefault(y[2],y) for y in c if y[1]]      # one opt-in per definition of the class
        for y in one.values():
            for m in [z for q in y[1] for z in re.findall(r'(?<!!)defined\((\w+)\)',q)]:
                if '#define '+m not in out: out.append('#define '+m)
    return out
def attempt(r,place,padcut,own=False,allown=False):
    """one try: returns (ok, text, why, notes)"""
    t=srcfix.f(r.o,r.src); D=r.defs(t); notes=[]; lines=[]; done=set(); drop=[]; fw=set(); todo=list(r.ds.items())
    loc=lambda q:q in D and D[q]['file']=='<stdin>'
    keep={q for q in r.ds}
    if not own:
        lf=(r.leaf or '').split('@')
        for q,(c,_) in r.ds.items():
            isbase=any(q!=k and q in {look(D,b,k) for b in bnames(D[k]['bases'])} for k in D if loc(k))
            if isbase and c and RC.get(c,(None,))[0] and sh(q)==sh(c) and sh(q) not in lf[1:2] and '@'+sh(q)+'@' not in (r.leaf or ''): keep.discard(q)
    if not own and any(q not in keep for q in r.ds): notes.append('base from the shared header')
    todo=[(q,c) for q,(c,_) in r.ds.items() if q in keep]
    obase={}
    plan=[]                                                  # (model class, pdb class, base list or None)
    while todo:
        q,c=todo.pop(0)
        if q in done or not c: continue
        done.add(q)
        if q not in D: return False,t,'model class %s not defined'%q,notes
        if not loc(q):                                       # shared class over a base the row models itself
            for b in allbases(c):
                m=next((k for k in D if loc(k) and sh(k)==sh(b)),None)
                if m: keep.add(m); todo.append((m,b))
            continue
        if V.decl(c) is None: return False,t,'no PDB record of %s'%c,notes
        pb=bases(c); mb=[look(D,b.split('<')[0] if '<' not in b else b,q) or b for b in bnames(D[q]['bases'])]
        same=[sh(x) for x in mb if sh(x) not in TRIV]==[sh(x) for x in pb]
        for b in pb:
            m=next((x for x in mb if sh(x)==sh(b)),None)
            if m and m in D and not loc(m) :
                stt=need.state(D[m]['body'],b,V)
                if stt and not stt[0] and not stt[1]: continue
                if RC.get(b,(None,))[0] and RC[b][1]: lines+=[l for l in RC[b][0] if l not in lines]
                continue
            if m and loc(m) and (m in keep or allown or not RC.get(b,(None,))[0]): todo.append((m,b)); keep.add(m); continue        # emitted itself: stays local
            if RC.get(b,(None,))[0] and RC[b][1]: lines+=[l for l in RC[b][0] if l not in lines]
            elif m and loc(m): todo.append((m,b)); keep.add(m); continue
            else: return False,t,'no shared definition of base %s'%b,notes
        if not same:
            for x in mb:
                if loc(x) and x not in keep and sh(x) not in TRIV: drop.append(x)
        else:
            for x in mb:
                if loc(x) and x not in keep and sh(x) not in TRIV: drop.append(x)
        plan.append((q,c,None if same else pb)); obase[q]=[look(D,b,q) or b for b in bnames(D[q]['bases'])]
    # bases of dropped classes go too
    i=0
    while i<len(drop):
        for b in bnames(D[drop[i]]['bases']):
            x=look(D,b,drop[i])
            if x and loc(x) and x not in keep and x not in drop: drop.append(x)
        i+=1
    if not plan and not drop:
        e,tb,_=ct.row(r.o,inc=OV,src=t)
        if e: return False,t,'compile (header edit alone): '+e[0].split(' error: ')[1][:200],notes
        return finish(r,t,[],[],[],place,notes+['header edit alone'],[],[])
    pre=[]
    for x in set(drop):
        B=next((b for q,c,_ in plan for b in allbases(c) if sh(b)==sh(x)),None)
        if not B and len(drop)==1: B=next((b for q,c,_ in plan for b in bases(c)),None)
        if B: pre+=[m for m in wantmacros('{'+D[x]['body']+'}',B,sh(x)) if m not in pre]
    # room for the bases: what a stand-in base had left out
    delta={}
    for q,c,b in plan:
        ob=[x for x in obase[q] if sh(x) not in TRIV]; nb=bases(c)
        if all(loc(x) and x in keep for x in ob) and [sh(x) for x in ob]==[sh(x) for x in nb]: continue
        so=ct.sizes(r.o,r.src,ob,OV) if ob else {}
        hb=[x for x in nb if RC.get(x,(None,))[0] and RC[x][1]]
        pr='\n'.join(dict.fromkeys(l for x in hb for l in RC[x][0]))+'\n'
        sn=ct.sizes(r.o,'\n'.join(sorted(pr.split('\n'),key=lambda l:not l.startswith('#define'))),hb,OV)
        for x in nb:
            if x not in sn: 
                m=next((z for z in ob if sh(z)==sh(x)),None); sn[x]=so.get(m)
        if None in so.values() or None in sn.values(): continue
        a=sum(so.values()) if ob else (4 if re.search(r'\bvirtual\b',edit.strip(D[q]['body'])) else 0); delta[q]=sum(sn.values())-a
    ed0=None
    # edits from the bottom up
    ed=[(D[q]['line'],'rw',q,c,b) for q,c,b in plan]+[(D[q]['line'],'cut',q,None,None) for q in set(drop)]
    for ln,k,q,c,b in sorted(ed,key=lambda z:-z[0]):
        if k=='cut': t=cut(t,q,ln); continue
        n,no=edit.rewrite(t,q,Al(q,c),ln)
        if n is None: return False,t,no,notes
        t=n; notes+=no
        if b is not None: t=setbases(t,q,b,ln)
        if delta.get(q) and not padcut:
            y=pad(t,q,ln,delta[q]); 
            if y is None: notes.append('no room for the base of %s (%+d bytes)'%(q,delta[q]))
            else: t=y; notes.append('pad of %s made %d bytes smaller for the real base'%(q,delta[q]))
        if padcut:
            a,o,e=edit.find(t,q,ln); s,it=edit.items(t,o,e)
            pads=[x for x in it if x[0]=='member' and re.match(r'\s*(unsigned\s+)?char\s+\w*\s*\[',s[x[1]:x[2]])]
            if not pads: return False,t,'no pad',notes
            t=t[:pads[0][1]]+t[pads[0][2]:]
    clss=[c for _,c,_ in plan]
    # a small stand-in of a global type inside the class's namespace would be taken for the real one
    use=set()
    for c in clss:
        for m,k,w in V.decl(c) or []:
            if k: use|={n for tg,n in m['use'] if '::' not in n and '<' not in n}
    for k in [k for k in D if '::' in k and loc(k) and sh(k) in use and k.rpartition('::')[0] in {c.rpartition('::')[0] for c in clss}]:
        h='engine/%s.h'%sh(k)
        if os.path.exists(W+'rebuild/include/'+h) and edit.find(t,sh(k)): t=cut(t,sh(k),None); lines+=['#include "%s"'%h]; notes.append('%s from its shared header'%sh(k))
    r.new=None
    ns={q:c for q,c,_ in plan if '::' in c and '::' not in q and c in V.P.full and '<' not in c and edit.find(t,q) and c.rpartition('::')[0] not in V.P.full}
    if ns:                                                     # retail's class stands in a namespace, the model does not
        N=sorted({c.rpartition('::')[0] for c in ns.values()})[0]; p=min(edit.find(t,q)[0] for q in ns); p=t.rfind('\n',0,p)+1
        if not re.search(r'^\s*namespace\s',t[p:],re.M):
            t=t[:p]+''.join('namespace %s {\n'%z for z in N.split('::'))+t[p:].rstrip()+'\n'+'}'*len(N.split('::'))+'\n'; r.new=r.leaf
            m=re.match(r'^\?(?:\?[01]|\w+@)(\w+)@@',r.new)
            if m and m.group(1) in {sh(q) for q in ns}: r.new=r.new.replace(m.group(1)+'@@',m.group(1)+'@'+'@'.join(reversed(N.split('::')))+'@@',1)
            else: r.new=None
    an=[q for q,c,_ in plan if c not in V.P.full and "`anonymous-namespace'::"+c in V.P.full and edit.find(t,q)]
    if an and not re.search(r'^\s*namespace\s*\{',t,re.M):       # retail's class stands in an anonymous namespace
        if not any(sh(q)+'@' in (r.leaf or '') for q in an):   # only a class the row uses: the row's own class stands outside
            for q in an: a,_,e=edit.find(t,q); a=t.rfind('\n',0,a)+1; e=t.find(';',e)+1; t=t[:a]+'namespace {\n'+t[a:e]+'\n}'+t[e:]
            p=None
        else: p=min(edit.find(t,q)[0] for q in an); p=t.rfind('\n',0,p)+1; t=t[:p]+'namespace {\n'+t[p:].rstrip()+'\n}\n'
        for q in an:                                          # a friend declaration in front of it
            m=re.search(r'\bfriend\s+(class|struct)\s+'+sh(q)+r'\s*;',t)
            if m and p and m.start()<p:
                t=t[:m.start()]+'friend %s ::%s;'%(m.group(1),sh(q))+t[m.end():]; c=max([z.start() for z in re.finditer(r'^(class|struct)\s+\w+[^;\n]*\{',t[:m.start()],re.M)]+[0]); t=t[:c]+'namespace { %s %s; }\n'%(m.group(1),sh(q))+t[c:]
        r.new=r.leaf
        for q in an: r.new=re.sub(r'(?<=[@01])'+sh(q)+'@(?!\\?A0x)',sh(q)+'@?A0x00000000@',r.new,count=1) if re.search(r'^\?(\?[01]|\w+@)'+sh(q)+'@@',r.new) else r.new
    inc,fwd,nested=edit.forwards(V,clss)
    return finish(r,t,lines,inc,fwd,place,notes,pre,[q for q,_,_ in plan]+drop)
def pad(t,q,ln,d):
    a,o,e=edit.find(t,q,ln); s,it=edit.items(t,o,e)
    for x in it:
        if x[0]!='member' or edit.fname(s[x[1]:x[2]]) or re.match(r'\s*(typedef|friend|enum|static|class\s+\w+\s*;)',s[x[1]:x[2]]): continue
        m=re.match(r'(\s*(?:unsigned\s+|signed\s+)?(?:char|BYTE|__int8)\s+\w*\s*\[)([^\]]+)(\]\s*;)\s*$',s[x[1]:x[2]])
        if not m:
            if d<0:
                ls=t.rfind('\n',0,x[1])+1
                return t[:ls]+'    unsigned char _tail_of_base[%d];                      // the shared base class is %d bytes shorter than retail\'s\n'%(-d,-d)+t[ls:]
            return None
        try: n=int(eval(re.sub(r'\b0+(\d)',r'\1',m.group(2)),{}))-d
        except Exception: return None
        if n<0: return None
        return t[:x[1]]+(m.group(1)+(hex(n) if n>9 else str(n))+m.group(3) if n else '')+t[x[2]:]
    return None
def dropenum(r,x,c):
    return True
def scaffold(t,m,V):
    """a constructor that names the base's real arguments, for the scaffolding that only makes the compiler write the table"""
    k=re.search(r"(?:implicit default )?constructor for '([\w:]+)' must explicitly initialize the base class '([\w:]+)'",m)
    if not k: return None
    X,B=k.group(1),k.group(2); r=None
    for b in sorted((q for q in V.P.full if sh(q)==sh(B)),key=len):
        r=V.rec(b)
        if r: break
    c=[z for z in (r or [0,[]])[1] if z['name']==sh(B) and not z['artificial'] and z['key'][1] and sh(B) not in z['key'][1]]
    if not c: return None
    al=edit.split(c[0]['key'][1]); par=[]; 
    for i,z in enumerate(al):
        z=z.strip(); par.append(z+' a%d'%i if not z.endswith(')') else z)
    ps=', '.join(par); ar=', '.join('a%d'%i for i in range(len(al))); x=sh(X)
    f=edit.find(t,x)
    if not f: return None
    a,o,e=f; body=t[o:e]; s=edit.strip(t)
    z=re.search(r'(?<![~\w])'+x+r'\s*\(\s*(void)?\s*\)',s[o:e])
    if z:
        w=body[z.end():]; j=re.match(r'\s*(:?)',w)
        if j.group(1): new=body[:z.start()]+x+'('+ps+') : '+sh(B)+'('+ar+'), '+w[j.end():].lstrip()
        elif re.match(r'\s*\{',w): new=body[:z.start()]+x+'('+ps+') : '+sh(B)+'('+ar+')'+w
        else: return None
        t=t[:o]+new+t[e:]
    else: t=t[:o+1]+'\npublic:\n    '+x+'('+ps+') : '+sh(B)+'('+ar+') { }          // scaffolding for the table'+(('\n'+('private:' if t[a:a+5]=='class' else 'public:'))+'')+t[o+1:]
    s=edit.strip(t); n=0
    for z in reversed(list(re.finditer(r'\bnew\s*(\([^)]*\)\s*)?((?:\w+::)*)'+x+r'\b(\s*\(\s*\))?(?!\s*\()',s))):
        # the enclosing function takes the arguments
        i=z.start(); d=0
        while i>0 and not (s[i]=='{' and d==0):
            d+=s[i]=='}'; d-=s[i]=='{'; i-=1
        h=s.rfind('(',0,i); q=s.find(')',h)
        old=s[h+1:q].strip()
        t=t[:z.start()]+z.group(0)[:len(z.group(0))-len(z.group(3) or '')]+'('+ar+')'+t[z.end():]
        t=t[:h+1]+(ps if old in('','void') else t[h+1:q]+', '+ps)+t[q:]; n+=1; s=edit.strip(t)
        break
    return t if n else None
IDX={}
def hclass(c):
    """header of the engine folder that defines class c"""
    if not IDX: IDX.update(pickle.load(open(R+'hidx.pkl','rb')))
    return IDX.get(sh(c),[])
def anymac(name,c):
    out=[]
    for h in hclass(c):
        t=open(W+'rebuild/include/'+h,errors='replace').read()
        for a,o,e in edit.finds(t,sh(c)):
            s,it=edit.items(t,o,e)
            for x in it:
                if x[0]=='member' and x[3] and re.search(r'\b'+re.escape(name)+r'\s*(\(|\[|;)',s[x[1]:x[2]]):
                    ms=[z for q in x[3] for z in re.findall(r'(?<!!)defined\((\w+)\)',q)]
                    if ms: out.append(ms)
    return out
class Al:
    """the virtual functions of PDB class c under the model's name q"""
    def __init__(s,q,c): s.c=c; s.q=q; s.P=V.P
    def decl(s,cls):
        d=V.decl(s.c)
        if d and sh(s.q)!=sh(s.c):
            d=[({**m,'name':m['name'].replace('~'+sh(s.c),'~'+sh(s.q)),'text':m['text'].replace('~'+sh(s.c),'~'+sh(s.q))},k,w) for m,k,w in d]
        return d
def compose(t,lines,inc,fwd,place,extra):
    if re.search(r'namespace\s+std\s*\{',t): inc=[l for l in inc if 'stlport' not in l]
    """preamble in: defines before the first line of code, includes there or behind the row's own last leading include"""
    L=t.split('\n'); i=0
    while i<len(L) and (not L[i].strip() or L[i].strip().startswith('//')): i+=1
    have=set(re.sub(r'\s+//.*','',l).strip() for l in L)
    df=[l for l in extra+[l for l in lines if l.startswith('#define')] if l not in have]
    ic=[l for l in [l for l in lines if not l.startswith('#define')]+inc if l not in have]
    j=i
    if place=='after':
        d=0
        for k in range(i,len(L)):
            s=L[k].strip()
            if re.match(r'#\s*include',s) and d==0: j=k+1
            if re.match(r'#\s*if',s): d+=1
            elif re.match(r'#\s*endif',s): d-=1
            elif s and not s.startswith(('#','//')) and not re.match(r'(class|struct|enum|template|void|extern|union)\b[^{]*;\s*(//.*)?$',s): break
    return '\n'.join(L[:i]+df+L[i:j]+ic+fwd+L[j:])
HM={}
def mac(m):
    if not HM:
        for d,_,fs in os.walk(W+'rebuild/include'):
            for f in fs:
                for z in re.findall(r'FABLE_RETAIL_\w+',open(os.path.join(d,f),errors='replace').read()): HM[z]=1
    return m in HM
def finish(r,t,lines,inc,fwd,place,notes,pre,mine):
    fwd0=[]; r_inc=[]; extra=list(pre); cutc=[]; fwd=list(fwd); lines=list(lines)
    for step in range(14):
        x=compose(t,fwd0+lines,inc,fwd,place,extra); e,tb,fn=ct.row(r.o,inc=OV,src=x)
        if not e: break
        m=e[0].split(' error: ')[1]; w=int(re.search(r':(\d+):\d+: ',e[0]).group(1)) if '<stdin>' in e[0] else None
        k=re.match(r"redefinition of '([\w:]+)'",m) or re.match(r"redefinition of '([\w:]+)' as different",m)
        if k and '<stdin>' in e[0] and not re.search(r'enumerator|variable',m):
            c=k.group(1); f=edit.find(x,c,w)
            z=re.search(r'\benum\s+'+sh(c)+r'\s*\{[^}]*\}\s*;',t)
            if not f and z and dropenum(r,x,c): t=t[:z.start()]+t[z.end():]; continue
            if f:
                if sh(c) in {sh(q) for q in mine}: notes.append('class itself from the shared header: '+c)
                y=cut(t,c,w-(x.count('\n')-t.count('\n'))) if edit.find(t,c) else None
                if y and y!=t:
                    t=y; cutc.append(c); z='#define FABLE_RETAIL_'+sh(c).upper()
                    if z not in extra and z not in lines and z not in t and mac(z[8:]): extra.append(z)
                    continue
        if k and '<stdin>' not in e[0] and place=='top': pass
        z='#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY'
        if "'GetRefCount' in 'CEnginePersistentPrimitiveBase'" in m and z not in extra: extra.append(z); continue
        k=re.search(r'define (FABLE_RETAIL_\w+) before including',m)
        if k and '#define '+k.group(1) not in lines[:1] :
            z='#define '+k.group(1); lines=[z]+[l for l in lines if l!=z]; extra=[l for l in extra if l!=z]
            if not any(l==z for l in getattr(r,'pre_',[])): r.pre_=getattr(r,'pre_',[])+[z]; continue
        if re.search(r"static_cast from '(const )?(CBaseObject|CThing) \*' to '(const )?(CBaseObject|CThing) \*'",m) and '#include "engine/CThing.h"' not in lines:
            lines=['#define FABLE_RETAIL_CTHING','#include "engine/ETCInterfaceType.h"','#include "engine/CThing.h"']+[l for l in lines if l!='#define FABLE_RETAIL_CTHING']; t=re.sub(r'^\s*#\s*include\s+"engine/CThing\.h"[^\n]*\n','',t,flags=re.M); continue
        nm=re.search(r"no member named '([\w~]+)' in '([\w:]+)'",m) or re.search(r"no matching (?:member function|constructor) for (?:call to|initialization of) '([\w:]+)'(())",m) or re.search(r"too (?:few|many) arguments to function call(())(())",m) or re.search(r"use of undeclared identifier '(\w+)'(())",m) or re.search(r"no viable conversion from.*(())(())$",m)
        ad=False
        if nm and nm.group(2):
            for ms in anymac(nm.group(1),nm.group(2)):
                z=['#define '+u for u in ms if '#define '+u not in extra+lines]
                if z: extra+=z; ad=True; break
            if ad: continue
        y=scaffold(t,m,V) if w else None
        if y: t=y; notes.append('scaffolding calls the real constructor'); continue
        if nm:
            a,b=nm.group(1),nm.group(2)
            for B in list(RC):
                l,h=RC[B]
                if not l or not any(z in lines for z in l if z.startswith('#include')): continue
                if B not in MC: MC[B]=macros(B)
                for q in (sh(a or ''),):
                    for ms in MC[B].get(q,[]):
                        z=['#define '+u for u in ms if '#define '+u not in extra and '#define '+u not in lines]
                        if z:
                            e2,_,_=ct.row(r.o,inc=OV,src=compose(t,lines,inc,fwd,place,extra+z))
                            if len(e2)<len(e) or (e2 and e2[0].split(' error: ')[1]!=m) or not e2: extra+=z; ad=True; break
                    if ad: break
                if ad: break
        if ad: continue
        k=re.search(r"(?:unknown type name|incomplete type|undefined template|unknown class name|expected class name).*?'(?:const )?(C\w+)[^']*'",m)      # a shared header needs another one in front of it
        if k and '<stdin>' not in e[0]:
            z='#include "engine/%s.h"'%k.group(1); isi='incomplete' in m
            if os.path.exists(W+'rebuild/include/engine/%s.h'%k.group(1)) and z not in lines and z not in r_inc and (isi or 'class %s;'%k.group(1) in fwd0 or k.group(1)=='C3DVector'):
                r_inc.append(z); fwd0=[f for f in fwd0 if f!='class %s;'%k.group(1)]; d='#define FABLE_RETAIL_'+k.group(1).upper(); lines=([d] if d not in lines and d not in t and mac(d[8:]) else [])+[z]+lines; continue
        k=re.search(r"(?:unknown type name|use of undeclared identifier) '(C[A-Z0-9]\w*)'",m)
        if k and '<stdin>' not in e[0] and 'class %s;'%k.group(1) not in fwd0: fwd0.append('class %s;'%k.group(1)); continue
        k=re.search(r"type '([\w:]+)' is not a direct or virtual base of '([\w:]+)'",m)
        if k and w:
            c2=next((c for q,(c,_) in r.ds.items() if sh(q)==sh(k.group(2))),None); nb=bases(c2)[:1] if c2 else []
            y=re.sub(r'([:,]\s*)'+sh(k.group(1))+r'(\s*\()',lambda z:z.group(1)+sh(nb[0])+z.group(2),t) if nb else t
            if y!=t: t=y; notes.append('initialiser names the real base '+nb[0]); continue
        k=re.search(r"member initializer '([\w:]+)' does not name",m)
        if k and w and len(r.ds)==1:
            c2=next(iter(r.ds.values()))[0]; nb=bases(c2)[:1]
            y=re.sub(r'([:,]\s*)'+sh(k.group(1))+r'(\s*\()',lambda z:z.group(1)+sh(nb[0])+z.group(2),t) if nb else t
            if y!=t: t=y; notes.append('initialiser names the real base '+nb[0]); continue
        k=re.search(r"allocating an object of abstract class type '([\w:]+)'",m)
        if k and w:                                           # retail never makes one: the helper calls the destructor in place of the constructor
            X=k.group(1); s0=edit.strip(t); q=re.search(r'[\w \t*&:]+\b\w+\s*\([^()]*\)\s*\{[^{}]*\bnew\s+'+re.escape(sh(X))+r'\b[^{}]*\}',s0)
            if q:
                st=q.start()+len(q.group(0))-len(q.group(0).lstrip()); inn=re.search(r'namespace\s*\{[^{}]*$',s0[:st])
                h='void DestroyOne(%s* p)\n{\n    p->%s::~%s();\n}'%(X,sh(X),sh(X)); t=t[:st]+(h if inn else 'namespace {\n'+h+'\n}')+t[q.end():]; notes.append('helper destroys, the class is abstract'); continue
        # constructor arguments: pointer against reference
        k=re.search(r"no matching constructor for initialization of '([\w:]+)'",m)
        if k and w:
            y=args(r,t,lines,inc,fwd,place,extra,sh(k.group(1)),len(e))
            if y: t=y; notes.append('constructor arguments: pointer to reference'); continue
        for g in (re.search(r"no matching (?:constructor for initialization of|conversion for functional-style cast from .* to) '([\w:]+)'",m),re.search(r"no member named '([\w~]+)' in '([\w:]+)'",m),re.search(r"out-of-line definition of '([\w~]+)' does not match any declaration in '([\w:]+)'",m)):
            if not g: continue
            n,B=(sh(g.group(1)),g.group(1)) if g.lastindex==1 else g.groups()
            for b in [q for q in V.P.full if sh(q)==sh(B)][:3]:
                for z in (V.rec(b) or [0,[]])[1]:
                    if z['name']==n and z['prop'] in('','static') and not z['artificial']: HADD[b].add((z['access'],z['prop'],z['text']))
        g=re.search(r"constructor for '([\w:]+)' must explicitly initialize",m)
        if g:
            for b in [q for q in V.P.full if sh(q)==sh(g.group(1))][:3]:
                for z in (V.rec(b) or [0,[]])[1]:
                    if z['name']==sh(b) and z['prop']=='' and not z['artificial']: HADD[b].add((z['access'],z['prop'],z['text']))
        return False,x,'compile: '+m[:200]+(' (header)' if '<stdin>' not in e[0] else ''),notes
    else: return False,x,'compile: too many steps',notes
    ts=EM[r.o]
    if any(t2 not in tb for t2 in ts):
        _,tb2,_=ct.row(r.o,inc=OV,src=x,opt=['-femit-all-decls']); tb={**tb2,**tb}
    tj=clp.tabjudge(r.o,tb); bad=[k+' '+v for k,v in tj.items() if not v.startswith('right') and v!='not emitted']
    if bad: return False,x,'table: '+'; '.join(bad)[:500],notes
    if r.ncl>=6: return False,x,'no more tries',notes
    h=hash(x)
    if h in r.seen: return False,x,r.seen[h],notes
    r.seen[h]='cl: same text as before'
    r.ncl+=1; z=clp.judge(r.o,x.replace('\n','\r\n') if r.crlf else x,'new',new=getattr(r,'new',None),tj=True); r.cl=z
    if z['rc']: return False,x,'cl: '+z['msg'][-250:],notes
    g=re.search(r'call target: BAD .* @([0-9a-f]{8})',z['own']); g=g and re.match(r'\?\?[01]([\w@]+?)@@',DB['self'].get(g.group(1),''))
    if g:                                                     # retail calls a constructor or destructor that the shared base does not declare
        X='::'.join(reversed(g.group(1).split('@'))); ct_=z['own'].split('BAD')[1].count('??1')<1
        for ms in anymac(('' if ct_ else '~')+sh(X),X):
            q=['#define '+u for u in ms if '#define '+u not in extra+lines]
            if q and not getattr(r,'deep',0):
                r.deep=1
                try: a=finish(r,t,fwd0+lines,inc,fwd,place,notes+['opt-in for the constructor retail calls: '+' '.join(q)],extra+q,mine)
                finally: r.deep=0
                if a[0]: return a
        for z2 in (V.rec(X) or [0,[]])[1]:
            if z2['name']==('' if ct_ else '~')+sh(X) and (not z2['artificial']) and z2['prop'] in('','virtual'): HADD[X].add((z2['access'],z2['prop'],z2['text']))
    if not z['own'].startswith('same'): return False,x,'cl own: '+z['own'],notes
    bad=[k+' '+v for k,v in z['tabs'].items() if not v.startswith('right')]
    if bad: return False,x,'cl table: '+'; '.join(bad)[:500],notes
    r.ren=set(); return True,x,'',notes
def args(r,t,lines,inc,fwd,place,extra,cl,ne):
    s=edit.strip(t); best=None
    for m in re.finditer(r'[:,]\s*'+cl+r'\s*\(',s):
        o=m.end()-1; d=0
        for i in range(o,len(s)):
            if s[i]=='(' : d+=1
            elif s[i]==')':
                d-=1
                if d==0: break
        al=[a for a in edit.split(t[o+1:i])]; op=[]
        for a in al:
            b=a.strip(); c=[a]
            if b.startswith('&'): c.append(a.replace('&','',1))
            elif re.match(r'^\w+$',b) and not b.isdigit(): c+=[a.replace(b,'*'+b,1),a.replace(b,'&'+b,1)]
            op.append(c)
        if not al or len(al)>5: continue
        for pick in sorted(itertools.product(*op),key=lambda p:sum(x!=y for x,y in zip(p,al))):
            if list(pick)==al: continue
            y=t[:o+1]+','.join(pick)+t[i:]
            e,_,_=ct.row(r.o,inc=OV,src=compose(y,lines,inc,fwd,place,extra))
            if len(e)<ne and not (e and "constructor for initialization of '"+cl in e[0]): return y
    return None
def cutstd(t):
    """the row's own std containers out, the shared STLport header in"""
    while True:
        s=edit.strip(t); m=re.search(r'\bnamespace\s+std\s*\{',s)
        if not m: break
        d=0
        for i in range(m.end()-1,len(s)):
            d+=s[i]=='{'; d-=s[i]=='}'
            if d==0: break
        t=t[:m.start()]+('#include "stlport/fable_containers.h"\n' if 'stlport' not in t[:m.start()] else '')+t[i+1:].lstrip()
    return t
def fix(o):
    r=Row(o); r.ncl=0; r.cl=None
    if r.e0: return dict(ok=False,why='row does not compile with clang before the edit: '+r.e0[0][-150:],text=None,notes=[],hadd={})
    if not r.ds: return dict(ok=False,why='no PDB class behind the table',text=None,notes=[],hadd={})
    HADD.clear(); tried=[]; seen=set()
    for place,pad,own,al in (('after',0,0,0),('top',0,0,0),('after',0,1,0),('after',0,1,1),('top',0,1,1),('after',1,0,0),('top',1,0,0)):
        if place=='top' and any(q[1].startswith(('cl ','table','no pad','no shared','no PDB','model class')) for q in tried[-1:]): continue
        try: ok,x,why,no=attempt(r,place,pad,own,al)
        except Exception as ex: ok,x,why,no=False,None,'script: %r'%ex,[]
        if ok: return dict(ok=True,text=x,why='',notes=no,new=getattr(r,'new',None),cl=r.cl,mode=(place,pad,own,al),crlf=r.crlf,hadd={k:set(v) for k,v in HADD.items()})
        tried.append((x,why,no))
        if 'BROKEN' in why: break
    if re.search(r'^\s*namespace\s+std\s*\{',r.src,re.M):
        old=r.src; r.src=cutstd(old); r.ncl=max(0,r.ncl-3)
        for place,pad,own,al in (('after',0,0,0),('top',0,0,0),('after',0,1,1)):
            try: ok,x,why,no=attempt(r,place,pad,own,al)
            except Exception as ex: ok,x,why,no=False,None,'script: %r'%ex,[]
            if ok: return dict(ok=True,text=x,why='',notes=no+['containers from stlport/fable_containers.h'],cl=r.cl,mode=(place,pad,own,al,'std'),crlf=r.crlf,hadd={k:set(v) for k,v in HADD.items()})
            tried.append((x,'std: '+why,no))
    f=min(tried,key=lambda z:0 if z[1].startswith('cl') else 1 if z[1].startswith(('table','no more')) else 2)
    return dict(ok=False,text=f[0],why=f[1],notes=f[2],hadd={k:set(v) for k,v in HADD.items()},all=[z[1] for z in tried])
if __name__=='__main__':
    for o in sys.argv[1:]:
        z=fix(o); print(o,z['ok'],z['why'],z['notes'],z.get('mode'),(z.get('cl') or {}).get('own')); [print('   -',q) for q in z.get('all',[])]
        if z['text'] and os.environ.get('SHOW'): print(z['text'])
