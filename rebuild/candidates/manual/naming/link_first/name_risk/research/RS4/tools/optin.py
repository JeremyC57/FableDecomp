"""optin.py: for a function defined in a shared header: the macro whose branch only declares it (the definition stands in the `#else` of `#ifdef M`, or in `#ifndef M`)"""
import re,os
H=os.environ['S']+'/research/RS4/work/snap/rebuild/include/'
_c={}
def blocks(f):
    if f in _c: return _c[f]
    L=open(H+f,errors='replace').read().split('\n'); st=[]; R=[]
    for i,l in enumerate(L,1):
        m=re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b\s*(.*)',l)
        if not m: continue
        k,x=m[1],re.sub(r'//.*|/\*.*','',m[2]).strip()
        if k in('ifdef','ifndef','if'): st.append([k,x,i,None])
        elif k in('else','elif') and st: st[-1][3]=st[-1][3] or i
        elif k=='endif' and st: b=st.pop(); R.append((b[0],b[1],b[2],b[3],i))
    _c[f]=(L,R); return _c[f]
def macro(f,line,name):
    """[macros that switch the definition at f:line off and leave a declaration]"""
    try: L,R=blocks(f)
    except OSError: return []
    out=[]; n=re.escape(name[8:].strip() if name.startswith('operator') else name)
    for k,x,a,e,z in R:
        if not a<line<z: continue
        x2=re.sub(r'^!?\s*defined\s*\(?\s*(\w+)\s*\)?$',r'\1',x); neg=x.startswith('!')
        if k=='ifdef' or(k=='if' and x!=x2 and not neg):
            if e and line>e and re.fullmatch(r'FABLE_\w+',x2):
                t='\n'.join(L[a:e-1]); t=re.sub(r'//[^\n]*','',t)
                if re.search(n+r'\s*\([^{};]*\)[^{};]*;',t): out.append(x2)
        elif (k=='ifndef' or neg) and re.fullmatch(r'FABLE_\w+',x2) and line<(e or z):
            t='\n'.join(L[e:z-1]) if e else ''; t=re.sub(r'//[^\n]*','',t)
            if re.search(n+r'\s*\([^{};]*\)[^{};]*;',t): out.append(x2)
    return out
