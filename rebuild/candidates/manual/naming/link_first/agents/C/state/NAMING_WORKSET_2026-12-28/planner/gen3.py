"""gen3.py: respelling by the object: where the text calls (or defines) a function under a name that differs from the decided one only in identifiers, const or class key, the identifiers of the text are respelled. -> improve()"""
from pick import *
def toks(m):
    """mangled name -> [('i',identifier) | ('c',text)]; None when it cannot be read"""
    o=[];n=len(m);p=[0]
    def ident():
        j=m.index('@',p[0]);o.append(('i',m[p[0]:j]));p[0]=j+1
    def frag():
        c=m[p[0]]
        if c.isdigit():o.append(('c',c));p[0]+=1
        elif m.startswith('?$',p[0]):
            o.append(('c','?$'));p[0]+=2
            if m[p[0]]=='?':spec()
            else:ident()
            while m[p[0]]!='@':typ()
            o.append(('c','@'));p[0]+=1
        elif m.startswith('?A0x',p[0]):j=m.index('@',p[0]);o.append(('c','?A0x'));p[0]=j+1
        elif m[p[0]]=='?':raise ValueError
        else:ident()
    def spec():
        k=3 if m[p[0]+1]=='_' else 2;o.append(('c',m[p[0]:p[0]+k]));p[0]+=k
    def qual():
        while m[p[0]]!='@':frag()
        o.append(('c','@'));p[0]+=1
    def typ():
        c=m[p[0]]
        if c in'UVT':o.append(('c',c));p[0]+=1;qual()
        elif c=='W':o.append(('c','W4'));p[0]+=2;qual()
        elif m.startswith('$0',p[0]) or m.startswith('$D',p[0]):
            j=p[0]+2
            if m[j]=='?':j+=1
            j=j+1 if m[j].isdigit() else m.index('@',j)+1
            o.append(('c',m[p[0]:j]));p[0]=j
        elif c=='_':o.append(('c',m[p[0]:p[0]+2]));p[0]+=2
        else:o.append(('c',c));p[0]+=1
    if m[0]!='?':return None
    try:
        p[0]=1
        if m[1]=='?' and m[2]!='$':spec()
        qual();c=m[p[0]];o.append(('c',c));p[0]+=1
        if c in'0123456789':
            while p[0]<n:typ()
        else:
            if c in'QAIUEMBFJ':o.append(('c',m[p[0]]));p[0]+=1
            o.append(('c',m[p[0]]));p[0]+=1
            while p[0]<n:typ()
    except(ValueError,IndexError):return None
    return o
def diff(sn,R):
    """-> (id map, key map {class: 'class'/'struct'}, const?, access or None) or None"""
    x,y=toks(sn),toks(R)
    if not x or not y or len(x)!=len(y):return None
    M={};K={};con=None;acc=None;ACC=dict(Q='public',I='protected',A='private',U='public',M='protected',E='private');i0=next(i for i,q in enumerate(x) if q==('c','@'))
    fn=next((q[1] for q in y if q[0]=='i'),None)
    for i,(p,q) in enumerate(zip(x,y)):
        if p[0]!=q[0]:return None
        if p[0]=='i':
            if M.setdefault(p[1],q[1])!=q[1]:return None
        elif p[1]!=q[1]:
            if i==i0+1 and p[1] in ACC and q[1] in ACC and (p[1] in'QIA')==(q[1] in'QIA'):acc=ACC[q[1]]
            elif i==i0+2 and {p[1],q[1]}=={'A','B'}:con=q[1]=='B'
            elif {p[1],q[1]}=={'U','V'} and i+1<len(y) and y[i+1][0]=='i':K[y[i+1][1]]='class' if q[1]=='V' else 'struct'
            else:return None
    return {a:b for a,b in M.items() if a!=b},K,con,acc,fn
def apply_(t,M,K,con,acc,fn):
    b=bare(t);L=t.split('\n');BL=b.split('\n')
    if M:
        short={k for k in M if len(k)<=2};rx=re.compile(r'\b(%s)\b'%'|'.join(map(re.escape,sorted(M,key=len,reverse=True))))
        for i,l in enumerate(L):
            if re.match(r'\s*#\s*(include|define|if|elif|ifdef|ifndef|undef)',l) or l.startswith('// Leaf:') :continue
            code=len(re.split(r'//',l)[0]);old_=re.search(r'\b[Ww]as\b|formerly|before\)|replaced',l[code:]);L[i]=rx.sub(lambda m:M[m[0]] if m.start()<code or m[0] not in short and not old_ else m[0],l)
    t='\n'.join(L)
    for c_,k in K.items():
        old='struct' if k=='class' else 'class'
        if k=='class':t=re.sub(r'\bstruct(\s+%s\b[^;{()]*?)\{'%c_,r'class\1{ public:',t)
        t=re.sub(r'\b%s(\s+%s\b)'%(old,c_),k+r'\1',t)
    if con is not None and fn:
        def one_(m):
            pre=m.string[max(0,m.start()-3):m.start()]
            if re.search(r'(->|\.|=|\(|,|!)\s*$',pre) or re.match(r'\s*const\b',m.string[m.end(1):]):return m[0]
            return m[1]+' const'+m[2]
        if con:t=re.sub(r'(\b%s\s*\([^;{}()]*(?:\([^()]*\)[^;{}()]*)*\))(\s*(?:;|\{|$))'%fn,one_,t,flags=re.M)
        else:t=re.sub(r'(\b%s\s*\([^;{}]*?\))\s*const\b'%fn,r'\1',t)
    if acc and acc!='public' and fn:
        t,n=re.subn(r'(?m)^([ \t]*)([\w:<>*&,\s]*?[\s*&]%s\s*\([^;{}]*\)[^;{}]*;)'%fn,lambda m:m[1]+acc+': '+m[2].strip()+' public:',t,count=1)
        if not n:return None
    return t
def cands(f,r,t0):
    a=Q.fa(f);W_=[]
    if a in DEC and r['ownname'] and not good(a,r):W_.append((r['ownname'],DEC[a]))
    for x,sn in misfit(r):
        if x in DEC:W_.append((sn,DEC[x]))
    ds=[]
    for sn,R in dict.fromkeys(W_):
        d=diff(sn,R)
        if d and (d[0] or d[1] or d[2] is not None or d[3]):ds.append((sn,R,d))
    if not ds:return []
    def go(ds):
        x=t0
        for sn,R,d in ds:
            x=apply_(x,*d) if x else None
        if x and a in DEC:
            x=re.sub(r'(?m)^// Leaf:[ \t]*\S+',lambda m:'// Leaf: '+DEC[a],x,count=1) if LEAF.search(x) else x
        return x
    o=[]
    x=go(ds)
    if x:o.append(('names respelled: '+', '.join(dict.fromkeys('%s -> %s'%p for _,_,d in ds for p in d[0].items()))[:200],x))
    if len(ds)>1:
        for d in ds[:6]:
            y=go([d])
            if y:o.append(('names respelled: '+', '.join('%s -> %s'%p for p in d[2][0].items())[:200],y))
    return o
def leafline(f,x):
    a=Q.fa(f)
    if a not in DEC or LEAF.search(x):return x
    L=x.split('\n');k=0
    if L[0].startswith('//'):k=1
    L.insert(k,'// Leaf: '+DEC[a]);return '\n'.join(L)
def round_(H,n):
    R={};F=[f for f in H if '/src/' in f and Q.fa(f) and current(f)[0] is not None];R=run({Q.fa(f):current(f)[0] for f in F},FL={Q.fa(f):current(f)[2] for f in F},say='state');CD={}
    for f in F:
        r=R.get(Q.fa(f));t0=current(f)[0]
        if not isinstance(r,dict) or r['own']=='DIFFERENT':continue
        z=cands(f,r,t0);t1=leafline(f,t0)
        if t1!=t0:z=[(o,leafline(f,x)) for o,x in z]+[('// Leaf: line added',t1)]
        if z:CD[f]=z
    return improve(CD,H,'respelling %d'%n,7)
if __name__=='__main__':
    putsrc();H=how();LG={}
    for n in(1,2,3):
        L=round_(H,n);LG[n]=dict(L)
        if not L:break
    pickle.dump(LG,open(BD+'log3.pkl','wb'));tally(H)
