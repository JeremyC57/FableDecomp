"""locate.py: where a row's text declares a function: files of the row's include closure (rebuild/include, src/compiled), class regions, declaration lines."""
import re,os,functools
W=os.environ['FABLE_ROOT']; INC=W+'/rebuild/include'
OPS={'?0':'ctor','?1':'dtor','?4':'operator=','?A':'operator[]','?R':'operator()','?9':'operator!=','?H':'operator+','?B':'operator','??_G':'','?_G':''}
def qual(m):
    """(member, [scopes inner first]) for plain (template-free) and simply templated names; template scopes give their bare name"""
    if m.startswith('@'): return re.sub(r'@\d+$','',m[1:]),[]
    q=re.match(r'\?(\?_?[0-9A-Z])?(.*)',m)
    op,r=q.group(1),q.group(2); parts=[]
    # read fragments
    i=0; 
    def frag(i):
        if r.startswith('?$',i):
            j=r.index('@',i); name=r[i+2:j]; # skip template args: until matching '@' : approximate by scanning with depth
            d=1; k=j+1
            # arguments end at '@' where the next fragment starts: count nested names
            while k<len(r):
                if r[k]=='@' and d==1: return name,k+1
                if r[k] in 'VUT' : # class type: qualified name ends '@@'
                    k=skipname(k+1); continue
                if r.startswith('W4',k): k=skipname(k+2); continue
                if r.startswith('$$C',k): k+=4; continue
                if r.startswith('P6',k): k+=2; continue
                k+=1
            return name,k
        j=r.index('@',i); return r[i:j],j+1
    def skipname(i):
        while i<len(r) and r[i]!='@':
            if r[i].isdigit(): i+=1; continue
            _,i=frag(i)
        return i+1
    try:
        while i<len(r) and r[i]!='@':
            if r[i].isdigit(): parts.append('#'+r[i]); i+=1; continue
            n,i=frag(i); parts.append(n)
    except ValueError: pass
    if op:
        o=OPS.get(op,OPS.get('?'+op,op))
        if o=='ctor': return (parts[0] if parts else ''),parts
        if o=='dtor': return '~'+(parts[0] if parts else ''),parts
        return (o or op),parts
    return parts[0] if parts else '',parts[1:]
@functools.lru_cache(None)
def text(p):
    try: return open(p,encoding='utf-8',errors='replace',newline='').read()
    except OSError: return None
def blank(t):
    """comments and strings blanked, same length"""
    f=lambda m:re.sub(r'[^\n]',' ',m.group(0))
    t=re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"',f,t,flags=re.S)
    return re.sub(r'^[ \t]*#(?:[^\n]*\\\r?\n)*[^\n]*',f,t,flags=re.M)
btext=functools.lru_cache(None)(lambda p:blank(text(p) or ''))
@functools.lru_cache(None)
def includes(p):
    out=[]
    for q in re.findall(r'^[ \t]*#[ \t]*include[ \t]*"([^"\n]+)"',text(p) or '',re.M):
        for d in (os.path.dirname(p),INC,W+'/rebuild/src',W+'/rebuild/include/engine'):
            f=os.path.normpath(os.path.join(d,q))
            if os.path.exists(f): out.append(f); break
    return out
@functools.lru_cache(None)
def closure(p):
    seen=[];todo=[p]
    while todo:
        x=todo.pop(0)
        if x in seen: continue
        seen.append(x); todo+=includes(x)
    return seen
def regions(t,cls):
    out=[]
    for m in re.finditer(r'\b(class|struct)\s+(?:FABLE_\w+\s+)?(?:__declspec\([^)]*\)\s*)?(?:\w+\s*::\s*)*'+re.escape(cls)+r'\b[^;{(]*\{',t):
        i=m.end(); d=1
        while i<len(t) and d: d+={'{':1,'}':-1}.get(t[i],0); i+=1
        out.append((m.start(),m.end(),i,m.group(1)))
    return out
def find(src,m):
    """[(file, line number, line text, class key)] of declarations of mangled name m in the closure of src (own file first)"""
    name,sc=qual(m); hits=[]
    if not name or name.startswith('?'): return hits
    if name.startswith('operator') and len(name)>8: rx=re.compile(r'operator\s*'+re.escape(name[8:])+r'\s*\(')
    elif name=='operator': rx=re.compile(r'operator\s+[\w :*]+\(')
    else: rx=re.compile((r'~\s*'+re.escape(name[1:]) if name[0]=='~' else r'(?<![~\w])'+re.escape(name))+r'\s*(?:<[^;(]*>)?\s*\(')
    for f in closure(src):
        t=btext(f)
        if name.lstrip('~').split(' ')[0].replace('operator','operator') not in t and not name.startswith('operator'): continue
        regs=regions(t,sc[0]) if sc and not sc[0].startswith('#') and sc[0]!='std' else [(0,0,len(t),'')]
        for a,b,c,k in regs:
            for x in rx.finditer(t,b,c):
                ln=t.count('\n',0,x.start())+1; s=t.rfind('\n',0,x.start())+1; e=t.find('\n',x.start())
                l=(text(f)[s:e if e>0 else None]).strip()
                hits.append((f.replace(W+'/',''),ln,l,k))
    return hits
