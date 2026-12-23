"""src.py: textual source model: class bodies, include closure, where a name is declared"""
import sys,os,re,collections,functools
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from load import *
INCD=[W+'/rebuild/include']
def blank(t):
    """comments and strings replaced by spaces, same length"""
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'',lambda m:re.sub(r'[^\n]',' ',m.group(0)),t,flags=re.S)
CL=re.compile(r'\b(class|struct|union|namespace)\b((?:\s+(?:__declspec\([^)]*\)|FABLE_\w+))*)\s*([A-Za-z_]\w*)?\s*(<[^{};()]*>)?\s*(?::(?!:)([^{};]*))?\{')
def scopes(b):
    """list of dict(kind,name,targs,bases,start,body,end,parent) of a blanked text"""
    ends={}; st=[]
    for m in re.finditer(r'[{}]',b):
        if m.group()=='{': st.append(m.start())
        elif st: ends[st.pop()]=m.start()
    r=[]
    for m in CL.finditer(b):
        o=m.end()-1; r.append(dict(kind=m.group(1),name=m.group(3) or '',targs=(m.group(4) or ''),bases=(m.group(5) or '').strip(),start=m.start(),body=m.end(),end=ends.get(o,len(b)),namepos=m.start(3) if m.group(3) else -1))
    for i,s in enumerate(r):
        p=[t for t in r if t['body']<=s['start'] and s['end']<=t['end'] and t is not s]
        s['path']=[t['name'] for t in sorted(p,key=lambda t:t['start'])]+[s['name']]
    return r
@functools.lru_cache(None)
def load(p):
    t=open(p,encoding='utf-8',errors='replace').read(); b=blank(t); return t,b
@functools.lru_cache(None)
def sc(p): return scopes(load(p)[1])
INC=re.compile(r'^[ \t]*#[ \t]*include[ \t]*["<]([^">\n]+)[">]',re.M)
@functools.lru_cache(None)
def incs(p):
    r=[]
    for q in INC.findall(load(p)[0]):
        for d in (os.path.dirname(p),INCD[0]):
            f=os.path.normpath(os.path.join(d,q))
            if os.path.exists(f): r.append(f); break
    return r
@functools.lru_cache(None)
def closure(p):
    seen=[]; todo=list(incs(p)); s=set()
    while todo:
        q=todo.pop(0)
        if q in s: continue
        s.add(q); seen.append(q); todo+=incs(q)
    return seen
def inside(p,s,f):
    """offsets in the body of scope s (its own level only) where f( stands"""
    b=load(p)[1]; out=[]
    subs=[(t['body'],t['end']) for t in sc(p) if t['start']>s['body'] and t['end']<=s['end']]
    for m in re.finditer(r'(?<![\w~])'+re.escape(f)+r'\s*\(',b[s['body']:s['end']]):
        q=s['body']+m.start()
        if not any(x<=q<y for x,y in subs): out.append(q)
    return out
def depth0(p,q):
    """True when offset q is not in any function or class body (namespaces allowed)"""
    b=load(p)[1]; ns=[(t['body'],t['end']) for t in sc(p) if t['kind']=='namespace']
    d=b.count('{',0,q)-b.count('}',0,q); return d==sum(x<=q<y for x,y in ns)
