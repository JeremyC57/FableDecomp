"""need2.py : for every landed unit (thin rows follow their unit) a stored object that is still what the head compiles to, or 'compile'.
Stored sets: 29 December lp5 (4390cc42b0), 1 January used/obj (7f3f7e1130), 2 January hdobj (the commit checked out at the object's time). An object holds when its own text is the same and every repo header it reads is the same
after the switches that are new since (or gone since) are taken as undefined, and no file the unit reads defines one of them. Comments and blank lines do not count."""
import os,re,sys,subprocess,collections,time,datetime,bisect
t0=time.time(); W=os.environ['W']+'/'; S=os.environ['S']; G=lambda *x:subprocess.run(['git','-C',W,*x],capture_output=True).stdout.decode('latin1'); g=lambda *x:G(*x).split('\n')
F=[x for x in g('ls-files','rebuild/src') if x.endswith(('.cpp','.h'))]; P={x[-12:-4]:x for x in F if re.search(r'src/compiled/.*_[0-9a-f]{8}\.cpp$',x)}; I=re.compile(rb'^\s*#\s*include\s+["<]([^">]+)[">]',re.M); inc={}; TXT={}
def tx(f):
    if f not in TXT: TXT[f]=open(W+f,'rb').read()
    return TXT[f]
def kids(f):
    if f not in inc:
        R=[]
        for x in I.findall(tx(f)):
            x=x.decode('latin1')
            for c in (os.path.normpath('rebuild/include/'+x),os.path.normpath(os.path.dirname(f)+'/'+x)):
                if os.path.exists(W+c): R.append(c); break
        inc[f]=R
    return inc[f]
def reads(f):
    seen=set(); t=[f]
    while t:
        for k in kids(t.pop()):
            if k not in seen: seen.add(k); t.append(k)
    return seen
strip=lambda s:re.sub(r'/\*.*?\*/',' ',re.sub(r'//[^\n]*','',s.replace('\r','').replace('\\\n',' ')),flags=re.S)
CN=lambda s:set(re.findall(r'\b[A-Za-z_]\w*',' '.join(re.findall(r'^\s*#\s*(?:if|ifdef|ifndef|elif)\b(.*)$',s,re.M))))-{'defined'}
def simp(e,N):   # the expression with the names of N undefined: True, False, or its text left over (only defined(), !, &&, ||, brackets; anything else stays as it is)
    k=' '.join(e.split())
    if not any(re.search(r'\b%s\b'%n,e) for n in N): 
        return '('+re.sub(r'defined\s*\(?\s*(\w+)\s*\)?',r'D(\1)',k).replace(' ','')+')'
    t=re.findall(r'defined\s*\(\s*\w+\s*\)|defined\s+\w+|&&|\|\||!|\(|\)|\S',e); p=0
    def atom():
        nonlocal p
        x=t[p]; p+=1
        if x=='!': v=atom(); return (not v) if isinstance(v,bool) else '!'+v
        if x=='(': v=orr(); assert t[p]==')'; p+=1; return v
        m=re.match(r'defined\W+(\w+)',x)
        if not m: raise ValueError
        return False if m[1] in N else 'D(%s)'%m[1]
    def chain(sub,op,z):
        nonlocal p
        L=[sub()]
        while p<len(t) and t[p]==op: p+=1; L.append(sub())
        if z in L: return z
        L=[x for x in L if not isinstance(x,bool)]
        return (not z) if not L else L[0] if len(L)==1 else '('+op.join(L)+')'
    def andd(): return chain(atom,'&&',False)
    def orr(): return chain(andd,'||',True)
    v=orr()
    if p!=len(t): raise ValueError
    return v
def nrm(v): return v if isinstance(v,bool) else re.sub(r'^\((D\(\w+\))\)$',r'\1',re.sub(r'^\((!D\(\w+\))\)$',r'\1',v))
def cut(s,N):
    out=[]; st=[]   # [lines are kept here, a branch was surely taken, an #if line was written]
    for l in strip(s).split('\n'):
        m=re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)',l); on=all(x[0] for x in st)
        if not m:
            if on and l.strip(): out.append(' '.join(l.split()))
            continue
        k,e=m[1],m[2].strip(); e='defined(%s)'%e if k=='ifdef' else '!defined(%s)'%e if k=='ifndef' else e
        if k in('if','ifdef','ifndef'):
            v=nrm(simp(e,N)); st.append([v is not False,v is True,not isinstance(v,bool)])
            if st[-1][2] and on: out.append('#if '+v)
        elif k=='endif':
            x=st.pop()
            if x[2] and all(y[0] for y in st): out.append('#endif')
        else:
            x=st[-1]; up=all(y[0] for y in st[:-1]); v=True if k=='else' else nrm(simp(e,N))
            if x[1]: x[0]=False; continue
            if v is False: x[0]=False; continue
            if v is True:
                x[0]=x[1]=True
                if x[2] and up: out.append('#else')
            else:
                x[0]=True
                if up: out.append(('#elif ' if x[2] else '#if ')+v)
                x[2]=True
    return out
def neutral(a,b):
    x,y=strip(a),strip(b); N=CN(x)^CN(y)
    try: return (N if cut(a,N)==cut(b,N) else None)
    except (ValueError,AssertionError): return None
LOG=[]   # commits checked out, by time
for l in g('reflog','--date=unix','--format=%H %gd'):
    m=re.match(r'(\w{40}) HEAD@\{(\d+)\}',l)
    if m: LOG.append((int(m[2]),m[1]))
LOG.sort()
def at(t): return LOG[bisect.bisect_right(LOG,(t,'z'))-1][1]
def near(t):   # every commit that was checked out from 20 minutes before the object was written until then, and the one before
    i=bisect.bisect_right(LOG,(t,'z'))-1; j=bisect.bisect_left(LOG,(t-1200,'')); return tuple(dict.fromkeys(x[1] for x in LOG[max(0,min(i,j-1)):i+1]))
CH={}; NT={}
def changed(c):
    if c not in CH: CH[c]={x for x in g('diff','--name-only',c,'HEAD','--','rebuild/src','rebuild/include','rebuild/build_candidates.ps1') if x}
    return CH[c]
def nt(c,h):
    if (c,h) not in NT: NT[c,h]=neutral(G('show',c+':'+h),tx(h).decode('latin1')) if h in F2 else None
    return NT[c,h]
F2=set(x for x in g('ls-files','rebuild/include','rebuild/src') if x)
def cat(s): return {m[0].lower():m[1] for m in re.findall(r"Address = '(\w{8})'(?:(?!pscustomobject).)*?CompilerFlags = '([^']*)'",s,re.S)}
CAT={}; 
def flags(c):
    if c not in CAT: CAT[c]=cat(G('show',c+':rebuild/build_candidates.ps1'))
    return CAT[c]
DEF={}
def defs(f):
    if f not in DEF: DEF[f]=set(re.findall(r'^\s*#\s*define\s+(\w+)',tx(f).decode('latin1'),re.M))
    return DEF[f]
MM={}; RD={}
def holds(k,h,D):   # is header h of commit k the same for a unit that defines the names D ? every FABLE_ switch that nothing the unit reads defines counts as undefined
    if h not in F2: return False
    if (k,h) not in RD: o=G('show',k+':'+h); n=tx(h).decode('latin1'); RD[k,h]=(o,n,{x for x in CN(strip(o))|CN(strip(n)) if x.startswith('FABLE_')})
    o,n,C=RD[k,h]; d=frozenset(C&D); q=(k,h,d)
    if q not in MM:
        try: MM[q]=cut(o,C-d)==cut(n,C-d)
        except (ValueError,AssertionError): MM[q]=False
    return MM[q]
TH={a:k[0][-12:-4] for a,p in P.items() for k in [[x for x in kids(p) if x.endswith('.cpp')]] if k}
SETS=[]
for d,f in ((S+'/lanes/LK2/lp5/obj/',('4390cc42b0',)),(S+'/lanes/ED2/n1/w/J/w/used/obj/',('7f3f7e1130','6194141315')),(S+'/lanes/ED2/n1/w/J/hdobj/',None)): SETS.append((d,f,{x[:8] for x in os.listdir(d) if x.endswith('.obj')}))
fl=flags('HEAD'); c=collections.Counter(); why=collections.Counter(); O=open('w/M/units.tsv','w')
for a,p in sorted(P.items()):
    if a in TH: c['thin']+=1; O.write(a+'\tthin\t'+TH[a]+'\n'); continue
    r=reads(p); ok=D=None; w=set()
    for d,cm,H in SETS:
        if a not in H: continue
        t=int(os.path.getmtime(d+a+'.obj')); K=cm or near(t); n0=len(w)
        if D is None: D=set().union(defs(p),*(defs(f) for f in r),re.findall(r'/D ?"?(\w+)',fl.get(a,'')))
        bd=False
        for k in K:      # the object must hold against every commit it can have come from
            ch=changed(k)
            if p in ch: w.add('own text'); bd=True; break
            if flags(k).get(a)!=fl.get(a): w.add('flags'); bd=True; break
            bad=[h for h in r&ch if not holds(k,h,D)]
            if bad: w|={h[16:] for h in bad}; bd=True; break
        if bd: continue
        ok=d+a+'.obj'; c['object holds: '+d.split('/')[-3 if 'lp5' in d or 'used' in d else -2]]+=1; break
    if not ok: c['compile']+=1; why.update(w or {'no stored object'})
    O.write('%s\t%s\t%s\n'%(a,'have' if ok else 'compile',ok or ' '.join(sorted(w))))
print(len(P),'rows',dict(c),'%.0f s'%(time.time()-t0)); print(why.most_common(14))
