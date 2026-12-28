"""merge_hdr.py: hdr/ = today's text of every changed shared header with the hunks of all inc_* folders. HDR_FILES.tsv (header, new?, off by default?, new switches, folders),
HDR_CONFLICTS.tsv (what contradicts, and which form is proposed)."""
from conf import *
import hdr_edits
import shutil
CONF=[]
def versions():
    V=C.defaultdict(list)                    # rel path -> [(folder name, path, mtime)]
    for r in INC_ROOT:
        for d in sorted(glob.glob(r+'*/')):
            n=os.path.basename(d.rstrip('/'))
            if not re.match('inc_|host_|owner_',n):continue
            for b in(d,d+'tu/include/'):
                for sub in('engine','stlport','libpk',''):
                    for p in glob.glob(b+(sub+'/**/*' if sub else '*.h'),recursive=bool(sub)):
                        if os.path.isfile(p) and p.endswith(('.h','.inl')):p[len(b):] in KITHDR or p[len(b):] in HDR_DROP or V[p[len(b):]].append((n,p,os.path.getmtime(p)))
    for k in V:V[k]=sorted(set(V[k]),key=lambda x:(x[0]!='inc_merged',x[2]))
    return V
def hunks(B,p):
    """hunks of the file p against the lines B: (i1,i2,new lines); an insertion is slid until its #if/#endif are balanced"""
    with open(ORD+'.b','w',**enc) as f:f.write(''.join(B))
    with open(ORD+'.v','w',**enc) as f:f.write(rd(p).replace('\r\n','\n'))
    t=subprocess.run(['diff','-a','-U0',ORD+'.b',ORD+'.v'],capture_output=True).stdout.decode('utf-8','surrogateescape');H=[];cur=None
    for l in t.split('\n')[2:]:
        m=re.match(r'@@ -(\d+)(?:,(\d+))? \+\d+(?:,\d+)? @@',l)
        if m:
            n=int(m[2]) if m[2] is not None else 1;i=int(m[1])-(1 if n else 0);cur=[i,i+n,[]];H.append(cur)
        elif l[:1]=='+' and cur:cur[2].append(l[1:]+'\n')
    out=[]
    for i,j,X in H:
        if i==j:
            best=None
            for up in(1,0):
                a,Y=i,list(X)
                for _ in range(60):
                    if bal(Y) and (best is None or a<best[0]):best=(a,list(Y))
                    if up:
                        if a==0 or B[a-1]!=Y[-1]:break
                        a-=1;Y=[B[a]]+Y[:-1]
                    else:
                        if a>=len(B) or B[a]!=Y[0]:break
                        Y=Y[1:]+[B[a]];a+=1
            if best:i=j=best[0];X=best[1]
        out.append((i,j,tuple(X)))
    return out
IF=re.compile(r'\s*#\s*(if|ifdef|ifndef|endif|else|elif)\b')
def bal(Y):
    d=0
    for l in Y:
        m=IF.match(l)
        if m:
            if m[1][:2]=='if':d+=1
            elif m[1]=='endif':d-=1
            elif d==0:return False
            if d<0:return False
    return d==0
def units(Y):
    """balanced pieces: leading comments + one #if..#endif group, or a run of plain lines"""
    o=[];cur=[];d=0
    for l in Y:
        m=IF.match(l);cur.append(l)
        if m and m[1][:2]=='if':d+=1
        if m and m[1]=='endif':
            d-=1
            if d==0:o.append(tuple(cur));cur=[]
    if cur:o.append(tuple(cur))
    return o
mac=lambda Y:[x for l in Y for x in re.findall(r'\b(FABLE_\w+)\b',l) if IF.match(l)]
WM=re.compile(r'\bFABLE_\w+\b')
def allmacros():
    r=subprocess.run(r"grep -rhoE '\bFABLE_\w+\b' rebuild/include | sort -u",shell=True,cwd=W,capture_output=True,text=True,env=dict(os.environ,LC_ALL='C'));return set(r.stdout.split())
def orterm(a,b,c):
    """one line changed twice by an added || defined(X): both terms"""
    if len(b)!=1 or len(c)!=1 or len(a)!=1:return None
    r=lambda l:re.findall(r'\|\|\s*defined\s*\(?\s*\w+\s*\)?',l);s=a[0].rstrip()
    if not(b[0].startswith(s) and c[0].startswith(s)):return None
    x=b[0].rstrip()[len(s):];y=c[0].rstrip()[len(s):]
    if re.sub(r'\|\|\s*defined\s*\(?\s*\w+\s*\)?|\s','',re.sub('//.*','',x+y)):return None
    return (s+' '+' '.join(dict.fromkeys(r(x)+r(y)))+'\n',)
def merge(rel,vs):
    b=wt('rebuild/include/'+rel);o0=bt('rebuild/include/'+rel);names=[n for n,_,_ in vs]
    if o0 is None:                            # a new file: identical copies, or the newest / largest union
        T=C.OrderedDict()
        for n,p,_ in vs:T.setdefault(rd(p),[]).append(n)
        if len(T)>1:
            w=max(T,key=lambda t:([x in t for x in T].count(True),vs[[v[0] for v in vs].index(T[t][-1])][2]))
            CONF.append((rel,'new file with %d texts'%len(T),' | '.join(','.join(v) for v in T.values()),'the newest: '+','.join(T[w])))
            return w,True
        return next(iter(T)),True
    B=o0.replace('\r\n','\n').splitlines(True);ALL=C.OrderedDict()
    for n,p,_ in vs:
        for h in hunks(B,p):ALL.setdefault(h,[]).append(n)
    ins=C.OrderedDict();rep=[]
    for (i,j,X),who in ALL.items():
        if i==j:ins.setdefault(i,[]).append((X,who))
        else:rep.append([i,j,X,who])
    M=[]                                      # merged hunks
    for i,v in ins.items():
        U=[];key={}
        for X,who in v:
            pos=len(U);last=-1
            for u in units(X):
                if u in U:last=U.index(u);continue
                k=mac(u)[0] if mac(u) else None
                old=next((q for q in U if k and mac(q) and mac(q)[0]==k),None)
                if old is not None and set(mac(u))&set(mac(old))-allm:
                    CONF.append((rel,'same switch, two texts: '+k,'%s | %s'%(','.join(key[old]),','.join(who)),'the later one (%s): %s'%(','.join(who),'holds every line of the earlier' if all(l in u for l in old) else 'READ BOTH: lines of the earlier one are missing')))
                    U[U.index(old)]=u;last=U.index(u)
                else:
                    if last>=0:U.insert(last+1,u);last+=1
                    else:U.append(u);last=len(U)-1
                key[u]=who
        M.append((i,i,tuple(l for u in U for l in u)))
    rep.sort(key=lambda r:(r[0],r[1]));R=[]
    for r in rep:
        c=[q for q in R if q[0]<r[1] and r[0]<q[1]]
        if not c:R.append(r);continue
        if len(c)==1:
            q=c[0]
            if q[:2]==r[:2]:
                z=orterm(tuple(B[r[0]:r[1]]),q[2],r[2])
                if z:q[2]=z;q[3]=q[3]+r[3];continue
            lo=min(q[0],r[0]);hi=max(q[1],r[1]);b0=''.join(B[lo:hi]);f=lambda x:''.join(B[lo:x[0]])+''.join(x[2])+''.join(B[x[1]:hi])
            t,n=merge3(f(q),b0,f(r))
            if n==0:q[:]=[lo,hi,tuple(t.splitlines(True)),q[3]+r[3]];continue
            sup=set(q[2])<=set(r[2])
            CONF.append((rel,'overlapping change at line %d'%(r[0]+1),'%s | %s'%(','.join(q[3]),','.join(r[3])),('the later one (%s) holds every line of the earlier'%','.join(r[3])) if sup else 'the later one (%s): READ BOTH'%','.join(r[3])))
            q[:]=[lo,hi,tuple(f(r).splitlines(True)),r[3]]
        else:CONF.append((rel,'one change over several others at line %d'%(r[0]+1),','.join(r[3]),'left out: put it in by hand'))
    M+=[tuple(r[:3]) for r in R];M.sort(key=lambda h:(h[0],h[1]));o=[];at=0
    for i,j,X in M:o+=B[at:i];o+=X;at=max(at,j)
    t=''.join(o+B[at:])
    if b!=o0:                                 # $W has moved since the drafts
        t,n=merge3(t,o0.replace('\r\n','\n'),b.replace('\r\n','\n'))
        if n:CONF.append((rel,'%d conflicts with the newer tree'%n,','.join(names),'solve by hand in hdr/ (markers <<<<<<<)'))
    if '\r\n' in b:t=t.replace('\n','\r\n')
    return t,False
def simplify(e,new):
    """an #if expression with defined(NEW)=0, in one fixed spelling; '0'/'1' when it is decided"""
    k=re.findall(r'\d+|\w+|&&|\|\||[!()]|[<>=]=?|[^\s\w]',re.sub(r'//.*','',e));p=[0]
    def peek():return k[p[0]] if p[0]<len(k) else None
    def nx():p[0]+=1;return k[p[0]-1]
    def chain(op,sub):
        v=[sub()]
        while peek()==op:nx();v.append(sub())
        z,u=('0','1') if op=='&&' else ('1','0');w=[]
        for x in v:
            for y in (x[1] if isinstance(x,tuple) and x[0]==op else [x]):
                if y==z:return z
                if y!=u:w.append(y)
        return u if not w else w[0] if len(w)==1 else (op,w)
    def atom():
        t=nx()
        if t=='!':
            x=atom();return ('1' if x=='0' else '0') if x in('0','1') else x[1] if isinstance(x,tuple) and x[0]=='!' else ('!',x)
        if t=='(':
            x=orr()
            if peek()==')':nx()
            return x
        if t=='defined':
            b=peek()=='(' and nx();n=nx()
            if b and peek()==')':nx()
            return '0' if n in new else 'defined(%s)'%n
        r=t
        while peek() not in(None,'&&','||',')'):r+=nx()
        return r
    andd=lambda:chain('&&',atom)
    orr=lambda:chain('||',andd)
    def out(x):
        if isinstance(x,str):return x
        return '!'+out(x[1]) if x[0]=='!' else '('+x[0].join(map(out,x[1]))+')'
    try:return out(orr())
    except IndexError:return re.sub(r'\s+','',e)
def strip_new(t,new):
    """the text as a reader sees it who sets none of the new switches: #if groups on them resolved. A small unifdef"""
    t=re.sub(r'/\*.*?\*/',lambda m:'\n'*m[0].count('\n') or ' ',t,flags=re.S);t=re.sub(r'\\\n','',t);o=[];st=[]     # st: [state, live before, taken]; state k = keep directives
    simp=lambda e:simplify(e,new)
    live=lambda:all(s[0] in 'k1' for s in st)
    for l in t.split('\n'):
        m=re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)',l)
        if not m:
            if live():
                x=re.sub(r'\s+',' ',re.sub(r'//.*','',l)).strip()
                if x and not re.match(r'#\s*undef\s+(\w+)',x) or x and re.match(r'#\s*undef\s+(\w+)',x)[1] not in new:o.append(x)
            continue
        k,e=m[1],m[2]
        if k in('ifdef','ifndef','if'):
            q=re.sub(r'//.*','',e).strip()
            if k!='if':q=('!' if k=='ifndef' else '')+'defined(%s)'%(q.split()[0] if q else '?')
            v=simp(q);up=live()
            if not up:st.append(['d']);continue
            if v in'01' and v:st.append(['1' if v=='1' else '0','r',v=='1'])          # resolved group
            else:st.append(['k']);o.append('#if '+v)
        elif k=='endif':
            s=st.pop() if st else ['k']
            if s[0]=='e':s[0]='k'
            if s[0]=='k' and live():o.append('#endif')
            elif len(s)>1 and len(s)>3 and live():o.append('#endif')
        else:
            s=st[-1]
            if s[0]=='d':continue
            if s[0]=='e':s[0]='k'
            if s[0]=='k' and len(s)==1 and k=='elif' and simp(e)=='0':s[0]='e';continue          # an arm of a kept group that nobody can take
            if s[0]=='k' and len(s)==1:o.append('#'+k+(simp(e) if k=='elif' else ''));continue
            up=all(x[0] in'k1' for x in st[:-1])
            if s[2]:s[0]='0';continue                                                      # an arm was taken
            if k=='else':s[0]='1';s[2]=True
            else:
                v=simp(e)
                if v=='1':s[0]='1';s[2]=True
                elif v=='0':s[0]='0'
                else:                                                                       # #elif of an unknown: becomes the #if
                    s[:]=['k'];o.append('#if '+v)
    z=[];                                                                                    # an #if group that has become empty stands for nothing
    for x in o:
        if x=='#endif' and z and z[-1].startswith('#if '):z.pop()
        else:z.append(x)
    D={}                                                                                     # helper macros of the new switches (#define NEW text): put in
    for x in z:
        m=re.match(r'#\s*define\s+(\w+)(?:\s+(.*))?$',x)
        if m and m[1] in new:D[m[1]]=m[2] or ''
    if D:z=[re.sub(r'\s+',' ',re.sub(r'\b(%s)\b'%'|'.join(D),lambda m:D[m[1]],x)).strip() for x in z if not re.match(r'#\s*(define|undef)\s+(%s)\b'%'|'.join(D),x)]
    j=[]                                                                                     # line breaks between plain lines mean nothing
    for x in z:
        if j and x[0]!='#' and j[-1][0]!='#':j[-1]+=' '+x
        else:j.append(x)
    return j
if __name__=='__main__':
    allm=allmacros();V=versions();H=ORD+'hdr/';shutil.rmtree(H,ignore_errors=True);os.makedirs(H);OUT=[('header','new file','off by default','new switches','folders','first difference for a reader without the switches')];HM=C.defaultdict(set)
    for rel in sorted(V):
        t,new=merge(rel,V[rel]);b=wt('rebuild/include/'+rel);dn=os.path.dirname(rel)
        for x in sorted(set(re.findall(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"',t,re.M))-set(re.findall(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"',b or '',re.M))) if dn else ():
            # an include that found the main header in the agent's folder, but would find a neighbour of the same name in the tree
            if wt('rebuild/include/'+dn+'/'+x) is not None and wt('rebuild/include/'+x) is not None and not any(os.path.exists(os.path.dirname(p)+'/'+x) for _,p,_ in V[rel]):
                t=re.sub(r'(?m)^([ \t]*#[ \t]*include[ \t]+")%s"'%re.escape(x),lambda m:m[1]+'../'*(dn.count('/')+1)+x+'"',t);CONF.append((rel,'includes "%s": in the tree that is %s/%s, not the main header the draft was tested with'%(x,dn,x),','.join(n for n,_,_ in V[rel]),'mended here: "%s%s", as stlport/fable_map.h does'%('../'*(dn.count('/')+1),x)))
        if b is not None and t==b:OUT.append((rel,'-','unchanged','-',','.join(n for n,_,_ in V[rel]),''));continue
        t,no=hdr_edits.edit(rel,t);CONF.extend((rel,'condition of main (DECISIONS.md 35, hdr_edits.py) not put in',','.join(n for n,_,_ in V[rel]),x) for x in no)
        wr(H+rel,t);nm=sorted({x for l in t.split('\n') if IF.match(l) or re.match(r'\s*#\s*define\s',l) for x in WM.findall(l)[:1 if not IF.match(l) else None]}-allm);d=''
        if new and b is None:off='yes'
        else:
            x=strip_new(t.replace('\r\n','\n'),set(nm));y=strip_new(b.replace('\r\n','\n'),set(nm))
            if x==y:off='yes'
            else:
                off='NO';k=next((i for i in range(min(len(x),len(y))) if x[i]!=y[i]),min(len(x),len(y)));d='today: %s | new: %s'%(' / '.join(y[k:k+2])[:160],' / '.join(x[k:k+2])[:160])
        OUT.append((rel,'yes' if b is None else '-',off,','.join(nm) or '-',','.join(n for n,_,_ in V[rel]),d))
        L=t.split('\n')
        for i,l in enumerate(L):
            m=re.match(r'\s*#\s*if.*',l)
            if m:
                for x in WM.findall(l):
                    if x in nm and not x.endswith('_H'):
                        d=0;j=i
                        while j<len(L):
                            q=IF.match(L[j])
                            if q:d+=1 if q[1][:2]=='if' else -1 if q[1]=='endif' else 0
                            if d==0:break
                            j+=1
                        k=i
                        while k>0 and L[k-1].lstrip().startswith('//'):k-=1
                        for a in re.findall(r'0x([0-9A-Fa-f]{8})',' '.join(L[k:min(j+1,i+80)])):HM[a.lower()].add((rel,x))
    for a,v in sorted(HM.items()):
        if len({x for _,x in v})>1:CONF.append((','.join(sorted({r for r,_ in v})),'several new switches speak of 0x%s'%a.upper(),' | '.join(sorted({x for _,x in v})),'only a hint: look whether both make the same function; then the one that more drafts define stays (cookbook 16: existing switch before a new one, one form per home)'))
    tsv(ORD+'HDR_FILES.tsv',OUT);tsv(ORD+'HDR_CONFLICTS.tsv',[('header','what','folders / switches','proposal')]+CONF)
    for x in('.b','.v'):
        if os.path.exists(ORD+x):os.unlink(ORD+x)
    c=C.Counter(x[2] for x in OUT[1:]);h=sum('hint' in x[3] for x in CONF)
    print('headers: %d changed or new (%d new), off by default %d, text changes for everybody %d (%s); conflicts %d, hints %d'%(c['yes']+c['NO'],sum(x[1]=='yes' for x in OUT),c['yes'],c['NO'],', '.join(x[0] for x in OUT if x[2]=='NO'),len(CONF)-h,h))
