# tidy.py ROW...: make the scripted patches of the plans readable; every step is kept only when the object stays the same (all bytes but the time stamp)
from lib import *
from concurrent.futures import ThreadPoolExecutor
ARG=r'(?:[^<>]|<(?:[^<>]|<(?:[^<>]|<(?:[^<>]|<(?:[^<>]|<[^<>]*>)*>)*>)*>)*>)'
KEY=re.compile(r'\btemplate ?<|^\}; \}|^\}; typedef|\bnamespace \w+ \{|\btypedef |\bprivate: |\bprotected: ')
def split(l):
    """one declaration a line: at namespace level a line ends after `;`, after a namespace's `{` and after its `}`"""
    out=[]; cur=''; st=[]; i=0; ind=re.match(r' *',l)[0]
    def flush():
        nonlocal cur
        if cur.strip(): out.append(cur.strip())
        cur=''
    while i<len(l):
        ch=l[i]; cur+=ch
        ns=all(st)
        if ch=='{':
            isn=ns and re.match(r'\s*namespace \w+ \{$',cur) is not None; st.append(isn)
            if isn: flush()
        elif ch=='}':
            k=st.pop() if st else None
            if k is True or (k is None and not l[i+1:i+2]==';'): flush()
        elif ch==';' and ns: flush()
        i+=1
    flush()
    return [ind+x if len(out)==1 else x for x in out]
def fmt(t,hd):
    old=set(hd.split('\n')); out=[]
    for l in t.split('\n'):
        if l in old or not KEY.search(l) or l.startswith('#'): out.append(l); continue
        c=''; m=re.match(r'(.*?\S)(\s*)(//.*)$',l)
        if m: l,c=m[1],m[3]
        m=re.match(r'( *)(private|protected): (.*;) public:$',l)
        if m:
            b=m[1] or ' '
            out+=[m[1][4:]+m[2]+':',b+m[3]+('   '+c if c else ''),m[1][4:]+'public:']; continue
        q=split(l)
        if q:
            m=re.match(r'(.*\{) ?public:$',q[-1])
            if m and not re.match('namespace',q[-1]): q[-1:]=[m[1],'public:']
        if c:
            k=next((n for n,x in enumerate(q) if x.endswith('{') and not x.startswith('namespace')),max(i for i,x in enumerate(q) if x!='}')); q[k]+='   '+c
        out+=q
    return '\n'.join(out)
def strip_kw(t,hd):
    old=set(hd.split('\n')); o=[]
    for l in t.split('\n'):
        if l not in old:
            keep=[]
            l=re.sub(r'template ?<[^<>]*>',lambda m:(keep.append(m[0]),'\x01%d\x02'%(len(keep)-1))[1],l)
            l=re.sub(r'(?<=[<(,])( ?)(?:class|struct) (?=[\w:])',r'\1',l)
            l=re.sub('\x01(\\d+)\x02',lambda m:keep[int(m[1])],l)
        o.append(l)
    return '\n'.join(o)
def deduce(t,hd):
    old=set(hd.split('\n')); return '\n'.join(l if l in old or re.match(r'\s*(template|typedef|namespace)',l) else re.sub(r'(std::\w+)<%s*>(?=\()'%ARG,r'\1',l) for l in t.split('\n'))
def obj(a,k):
    o=L+'/obj/%s.tidy.obj'%a; r,m=cc(src(a),o,flags(a)); return (bytearray(open(o,'rb').read()) if r==0 else None),m
def norm(b): b[4:8]=b'\0\0\0\0'; return bytes(b)
def one(a):
    p=W+'/'+src(a); t0=open(p,newline='').read(); hd=head(src(a)); b,m=obj(a,0)
    if b is None: return a,'NOCOMPILE '+m[-400:]
    b=norm(b); t=t0; note=[]
    for i,(n,f) in enumerate((('fmt',fmt),('kw',strip_kw),('deduce',deduce))):
        u=f(t,hd)
        if u==t: continue
        open(p,'w',newline='').write(u); c,m=obj(a,i+1)
        if c is not None and norm(c)==b: t=u; note.append(n)
        else: note.append('NO-'+n+(' '+m[-160:].replace('\n',' ') if c is None else ' differs')); open(p,'w',newline='').write(t)
    q=W+'/'+tst(a); h2=head(tst(a)); x=open(q,newline='').read()
    if x!=h2: open(q,'w',newline='').write(fmt(x,h2))
    return a,' '.join(note)
if __name__=='__main__':
    with ThreadPoolExecutor(2) as ex:
        for r in ex.map(one,sys.argv[1:]): print(*r)
