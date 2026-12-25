#!/usr/bin/env python3
"""rowfix.py: turns the row-local stand-in class models behind a wrong class table into retail's declarations, tries it with ct.py and keeps it only
when (1) it compiles, (2) every wrong table of the row is right and none became wrong, (3) the row's own function compiles to the same instructions
at the same offsets (clang /O2), callee names apart. fix(addr) -> dict(ok, text, why, notes, renames)"""
import re,os,sys,pickle,collections,itertools
import ct,sites,edit,need,virt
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
        s.o=o; s.src=open(ct.path(o),encoding='utf-8',errors='surrogateescape',newline='').read(); s.crlf='\r\n' in s.src; s.src=s.src.replace('\r\n','\n')
        s.leaf=DB['self'].get(o); s.e0,s.a0=ct.asm(o,src=s.src); s.all=()
        s.tr=lambda x:x
        if not s.e0 and s.leaf not in s.a0:
            s.all=('-femit-all-decls',); e,a=ct.asm(o,src=ct.anon(s.src),opt=s.all)
            if not e and len(a)>=len(s.a0): s.a0=a; s.tr=ct.anon
            else: s.e0,s.a0=ct.asm(o,src=s.src,opt=s.all)
        s.ds={}                                               # model class (qualified) -> PDB class
        for t,vd in EM[o].items():
            rt=real.get(t,(None,))[0]
            if vd!='right' and rt and tcls(t): s.ds[tcls(t).replace('`anon`::','')]=(virt.tcls(rt),t)
    def defs(s,t): return sites.defs(sites.pp(s.o,inc=OV,src=t))
def cut(text,cls,line=None):
    f=edit.find(text,cls,line)
    if not f: return text
    a,o,e=f; q=text.find(';',e)+1; m=re.match(r'[ \t]*(//[^\n]*)?\n',text[q:]); q+=m.end() if m else 0
    st=text.rfind('\n',0,a)+1
    if text[st:a].strip() and not re.match(r'\s*template\s*<[^>]*>\s*$',text[st:a]): st=a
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
            if n: out.append((sig(z,n),x[3]))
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
        if any(not y[1] for y in c): continue
        for y in c[:1]:
            for m in [z for q in y[1] for z in re.findall(r'(?<!!)defined\((\w+)\)',q)]:
                if '#define '+m not in out: out.append('#define '+m)
    return out
def attempt(r,place,padcut,own=False):
    """one try: returns (ok, text, why, notes)"""
    t=r.src; D=r.defs(t); notes=[]; lines=[]; done=set(); drop=[]; fw=set(); todo=list(r.ds.items())
    loc=lambda q:q in D and D[q]['file']=='<stdin>'
    keep={q for q in r.ds}
    if not own:
        lf=(r.leaf or '').split('@')
        for q,(c,_) in r.ds.items():
            isbase=any(q!=k and q in {look(D,b,k) for b in bnames(D[k]['bases'])} for k in D if loc(k))
            if isbase and c and RC.get(c,(None,))[0] and sh(q)==sh(c) and sh(q) not in lf[1:2] and '@'+sh(q)+'@' not in (r.leaf or ''): keep.discard(q)
    if not own and any(q not in keep for q in r.ds): notes.append('base from the shared header')
    todo=[(q,c) for q,(c,_) in r.ds.items() if q in keep]
    plan=[]                                                  # (model class, pdb class, base list or None)
    while todo:
        q,c=todo.pop(0)
        if q in done or not c: continue
        done.add(q)
        if q not in D: return False,t,'model class %s not defined'%q,notes
        if not loc(q): 
            continue
        if V.decl(c) is None: return False,t,'no PDB record of %s'%c,notes
        pb=bases(c); mb=[look(D,b.split('<')[0] if '<' not in b else b,q) or b for b in bnames(D[q]['bases'])]
        same=[sh(x) for x in mb if sh(x) not in TRIV]==[sh(x) for x in pb]
        for b in pb:
            m=next((x for x in mb if sh(x)==sh(b)),None)
            if m and m in D and not loc(m) :
                stt=need.state(D[m]['body'],b,V)
                if stt and not stt[0] and not stt[1]: continue
                if RC.get(b,(None,))[0]: lines+=[l for l in RC[b][0] if l not in lines]
                continue
            if m in keep and loc(m): todo.append((m,b)); continue        # emitted itself: stays local
            if RC.get(b,(None,))[0]: lines+=[l for l in RC[b][0] if l not in lines]
            elif m and loc(m): todo.append((m,b)); keep.add(m); continue
            else: return False,t,'no shared definition of base %s'%b,notes
        if not same:
            for x in mb:
                if loc(x) and x not in keep: drop.append(x)
        else:
            for x in mb:
                if loc(x) and x not in keep: drop.append(x)
        plan.append((q,c,None if same else pb))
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
    # edits from the bottom up
    ed=[(D[q]['line'],'rw',q,c,b) for q,c,b in plan]+[(D[q]['line'],'cut',q,None,None) for q in set(drop)]
    for ln,k,q,c,b in sorted(ed,key=lambda z:-z[0]):
        if k=='cut': t=cut(t,q,ln); continue
        n,no=edit.rewrite(t,q,Al(q,c),ln)
        if n is None: return False,t,no,notes
        t=n; notes+=no
        if b is not None: t=setbases(t,q,b,ln)
        if padcut:
            a,o,e=edit.find(t,q,ln); s,it=edit.items(t,o,e)
            pads=[x for x in it if x[0]=='member' and re.match(r'\s*(unsigned\s+)?char\s+\w*\s*\[',s[x[1]:x[2]])]
            if not pads: return False,t,'no pad',notes
            t=t[:pads[0][1]]+t[pads[0][2]:]
    clss=[c for _,c,_ in plan]
    inc,fwd,nested=edit.forwards(V,clss)
    return finish(r,t,lines,inc,fwd,place,notes,pre,[q for q,_,_ in plan]+drop)
class Al:
    """the virtual functions of PDB class c under the model's name q"""
    def __init__(s,q,c): s.c=c; s.q=q; s.P=V.P
    def decl(s,cls):
        d=V.decl(s.c)
        if d and sh(s.q)!=sh(s.c):
            d=[({**m,'name':m['name'].replace('~'+sh(s.c),'~'+sh(s.q)),'text':m['text'].replace('~'+sh(s.c),'~'+sh(s.q))},k,w) for m,k,w in d]
        return d
def compose(t,lines,inc,fwd,place,extra):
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
    fwd0=[]; extra=list(pre); cutc=[]; fwd=list(fwd); lines=list(lines)
    for step in range(14):
        x=compose(t,fwd0+lines,inc,fwd,place,extra); e,tb,fn=ct.row(r.o,inc=OV,src=x)
        if not e: break
        m=e[0].split(' error: ')[1]; w=int(re.search(r':(\d+):\d+: ',e[0]).group(1)) if '<stdin>' in e[0] else None
        k=re.match(r"redefinition of '([\w:]+)'",m) or re.match(r"redefinition of '([\w:]+)' as different",m)
        if k and '<stdin>' in e[0] and not re.search(r'enumerator|variable',m):
            c=k.group(1); f=edit.find(x,c,w)
            if f:
                if sh(c) in {sh(q) for q in mine}: notes.append('class itself from the shared header: '+c)
                y=cut(t,c,w-(x.count('\n')-t.count('\n'))) if edit.find(t,c) else None
                if y and y!=t:
                    t=y; cutc.append(c); z='#define FABLE_RETAIL_'+sh(c).upper()
                    if z not in extra and z not in lines and z not in t and mac(z[8:]): extra.append(z)
                    continue
        if k and '<stdin>' not in e[0] and place=='top': pass
        nm=re.search(r"no member named '([\w~]+)' in '([\w:]+)'",m) or re.search(r"no matching (?:member function|constructor) for (?:call to|initialization of) '([\w:]+)'(())",m) or re.search(r"too (?:few|many) arguments to function call(())(())",m) or re.search(r"use of undeclared identifier '(\w+)'(())",m) or re.search(r"no viable conversion from.*(())(())$",m)
        ad=False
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
        k=re.search(r"(?:unknown type name|use of undeclared identifier) '(C[A-Z]\w*)'",m)
        if k and '<stdin>' not in e[0] and 'class %s;'%k.group(1) not in fwd0: fwd0.append('class %s;'%k.group(1)); continue
        k=re.search(r"type '([\w:]+)' is not a direct or virtual base of '([\w:]+)'",m)
        if k and w:
            c2=next((c for q,(c,_) in r.ds.items() if sh(q)==sh(k.group(2))),None); nb=bases(c2)[:1] if c2 else []
            y=re.sub(r'([:,]\s*)'+sh(k.group(1))+r'(\s*\()',lambda z:z.group(1)+sh(nb[0])+z.group(2),t) if nb else t
            if y!=t: t=y; notes.append('initialiser names the real base '+nb[0]); continue
        # constructor arguments: pointer against reference
        k=re.search(r"no matching constructor for initialization of '([\w:]+)'",m)
        if k and w:
            y=args(r,t,lines,inc,fwd,place,extra,sh(k.group(1)),len(e))
            if y: t=y; notes.append('constructor arguments: pointer to reference'); continue
        return False,x,'compile: '+m[:200]+(' (header)' if '<stdin>' not in e[0] else ''),notes
    else: return False,x,'compile: too many steps',notes
    ts=EM[r.o]
    if any(t2 not in tb for t2 in ts):
        _,tb2,_=ct.row(r.o,inc=OV,src=x,opt=['-femit-all-decls']); tb={**tb2,**tb}
        if any(t2 not in tb for t2 in ts): _,tb2,_=ct.row(r.o,inc=OV,src=ct.anon(x),opt=['-femit-all-decls']); tb={**tb2,**tb}
    bad=[]
    for t2,vd in ts.items():
        rt=real.get(t2,(None,))[0]
        if not rt: continue
        nm=t2 if t2 in tb else next((z for z in tb if virt.tcls(z)==virt.tcls(rt) and z.split('@6B')[-1]==rt.split('@6B')[-1]),None)
        if nm is None: 
            c=[z for z in tb if virt.tcls(z)==virt.tcls(rt)]
            nm=c[0] if len(c)==1 else None
        j=judge(t2,tb[nm]) if nm else 'not emitted'
        if j!='right': bad.append(t2+' '+j)
    e,a1=ct.asm(r.o,inc=OV,src=r.tr(x),opt=r.all)
    if not e and r.leaf not in a1: e,a1=ct.asm(r.o,inc=OV,src=r.tr(x),opt=('-femit-all-decls',))
    if e: return False,x,'compile at /O2: '+e[0][:200],notes
    if r.leaf not in r.a0:                                    # cl emits it, clang does not: every function the two have in common must be equal
        com=[k for k in r.a0 if k in a1 and not k.startswith(('?dtor','L','$','_'))]; dif=[k for k in com if [z[0] for z in r.a0[k]]!=[z[0] for z in a1[k]]]
        if dif or not com: return False,x,'code of %s differs (own function not seen by clang)'%(dif or 'nothing in common'),notes
        notes=notes+['own function not emitted by clang: compared '+str(len(com))+' others']; r.ren=set()
        return (False,x,'table: '+'; '.join(bad)[:400],notes) if bad else (True,x,'',notes)
    if r.leaf not in a1: return False,x,'own function gone or renamed: '+str(r.leaf),notes
    ren=set(); A,B=r.a0.get(r.leaf),a1[r.leaf]
    if A is None: return False,x,'own function not found before',notes
    if [z[0] for z in A]!=[z[0] for z in B]: return False,x,'own code differs',notes
    for p,q in zip(A,B):
        for u,w2 in zip(p[1],q[1]):
            if u!=w2 and not u.startswith(('L','$','?dtor','___ehhandler')): ren.add((u,w2))
    if bad: return False,x,'table: '+'; '.join(bad)[:400],notes
    r.ren=ren
    return True,x,'',notes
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
def fix(o):
    r=Row(o)
    if r.e0: return dict(ok=False,why='row does not compile with clang before the edit: '+r.e0[0][-150:],text=None,notes=[],ren=[])
    if not r.ds: return dict(ok=False,why='no PDB class behind the table',text=None,notes=[],ren=[])
    HADD.clear()
    first=None
    for place,pad,own in (('after',False,False),('top',False,False),('after',False,True),('top',False,True),('after',True,False),('top',True,False)):
        try: ok,x,why,no=attempt(r,place,pad,own)
        except Exception as ex: ok,x,why,no=False,None,'script: %r'%ex,[]
        if ok: return dict(ok=True,text=x,why='',notes=no,ren=sorted(r.ren),pad=pad)
        if first is None or (first[1].startswith('compile') and not why.startswith(('compile','no pad'))): first=(x,why,no)
    return dict(ok=False,text=first[0],why=first[1],notes=first[2],ren=[],hadd={k:set(v) for k,v in HADD.items()})
if __name__=='__main__':
    for o in sys.argv[1:]:
        z=fix(o); print(o,z['ok'],z['why'],z['notes'],z['ren']); 
        if z['text']: print(z['text'])
