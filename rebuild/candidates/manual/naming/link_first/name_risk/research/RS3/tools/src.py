from common import *
import glob
_p=ME+'src.pkl'
def _scan():
    out={}
    for d,_,fs in os.walk(W+'/rebuild/src/compiled'):
        for f in fs:
            m=re.search(r'_([0-9A-Fa-f]{8})\.cpp$',f)
            if m: out[m.group(1).lower()]=d+'/'+f
    return out
if os.path.exists(_p): SRC=pickle.load(open(_p,'rb'))
else: SRC=_scan(); pickle.dump(SRC,open(_p,'wb'))
INC=W+'/rebuild/include/'
_c={}
def text(p):
    if p not in _c: _c[p]=open(p,errors='replace').read()
    return _c[p]
def nocom(t):
    t=re.sub(r'/\*.*?\*/',lambda m:re.sub(r'[^\n]',' ',m.group(0)),t,flags=re.S)
    return re.sub(r'//[^\n]*',lambda m:' '*len(m.group(0)),t)
_n={}
def clean(p):
    if p not in _n: _n[p]=nocom(text(p))
    return _n[p]
_i={}
def incs(p):
    if p not in _i:
        o=[]
        for m in re.finditer(r'^[ \t]*#[ \t]*include[ \t]*["<]([^">]+)[">]',clean(p),re.M):
            for b in (os.path.dirname(p)+'/',INC,INC+'engine/'):
                if os.path.exists(b+m.group(1)): o.append(os.path.normpath(b+m.group(1)));break
        _i[p]=o
    return _i[p]
_t={}
def closure(p):
    if p not in _t:
        s=[p];seen={p}
        while s:
            for i in incs(s.pop()):
                if i not in seen: seen.add(i);s.append(i)
        _t[p]=[p]+sorted(seen-{p})
    return _t[p]
def body(t,cls):
    """[(start of 'class', start of '{', end after '}', base clause)] of definitions of the plain class name in comment-free text t"""
    out=[]
    for m in re.finditer(r'\b(class|struct)\s+(?:__declspec\([^)]*\)\s*)?'+re.escape(cls)+r'\b(?!\s*<)([^;{}()]*)\{',t):
        i=m.end();d=1
        while i<len(t) and d:
            d+=(t[i]=='{')-(t[i]=='}');i+=1
        out.append((m.start(),m.end()-1,i,m.group(2).strip()))
    return out
