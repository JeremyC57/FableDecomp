"""dem.py: demangled parts of a name"""
import subprocess,re,functools
_C={}
def load(names):
    n=[x for x in set(names) if x not in _C and x[:1]=='?']
    for i in range(0,len(n),400):
        o=subprocess.run(['/usr/bin/llvm-undname']+n[i:i+400],capture_output=True,text=True).stdout.split('\n'); j=0; b=[q for q in o]
        # output: mangled, demangled (or error), blank
        k=0
        while k<len(b):
            if b[k] in _want(n[i:i+400]): _C[b[k]]=b[k+1] if k+1<len(b) else ''; k+=2
            else: k+=1
@functools.lru_cache(4)
def _w(t): return set(t)
def _want(l): return _w(tuple(l))
def dem(x): 
    if x[:1]!='?': return x
    if x not in _C: load([x])
    return _C.get(x,'')
def split(x):
    """dict(access, static, virtual, ret, cc, qual [..], args, const, data)"""
    d=dem(x)
    if x[:1]=='@':
        m=re.match(r'@(.+)@(\d+)$',x); return dict(acc='',st='',virt='',ret='',cc='__fastcall',q=[m[1]],args=None,const='',data=False,c=1) if m else None
    if x[:1]=='_':
        m=re.match(r'_(.+?)@(\d+)$',x); return dict(acc='',st='',virt='',ret='',cc='__stdcall' if m else '__cdecl',q=[m[1] if m else x[1:]],args=None,const='',data=not m,c=1)
    if not d or d.startswith('error'): return None
    m=re.match(r'(?:(public|protected|private): )?(static )?(virtual )?(.*)$',d); acc,st,virt,rest=m[1] or '',m[2] or '',m[3] or '',m[4]
    k=re.search(r'\b(__\w+call|__cdecl) ',rest)
    if not k or '`' in rest[:2]:
        return dict(acc=acc,st=st,virt='',ret='',cc='',q=quals(rest.split(' ')[-1]) if '(' not in rest else [rest],args=None,const='',data=True,c=0)
    ret=rest[:k.start()].strip(); cc=k[1]; r=rest[k.end():]
    # find the args: last top-level '('
    dp=0;i=len(r)-1
    e=r.rfind(')'); const=r[e+1:].strip(); i=e;dp=0
    while i>=0:
        if r[i]==')': dp+=1
        elif r[i]=='(':
            dp-=1
            if dp==0: break
        i-=1
    return dict(acc=acc,st=st,virt=virt,ret=ret,cc=cc,q=quals(r[:i]),args=targs(r[i+1:e]),const=const,data=False,c=0)
def quals(s):
    o=[];dp=0;c='';i=0
    while i<len(s):
        ch=s[i]
        if s.startswith('operator',i) and dp==0: c+=s[i:]; break
        if ch=='<': dp+=1
        elif ch=='>': dp-=1
        if ch==':' and dp==0 and s[i:i+2]=='::': o.append(c);c='';i+=2;continue
        c+=ch;i+=1
    return o+[c]
def targs(s):
    o=[];dp=0;c=''
    for ch in s:
        if ch in '<(': dp+=1
        elif ch in '>)': dp-=1
        if ch==',' and dp==0: o.append(c.strip());c='';continue
        c+=ch
    if c.strip(): o.append(c.strip())
    return o
