"""tidy.py FILE...: puts the comment block of a source on top again (the tool sets its switches and includes in front of it), leaves out a second equal #define and a second equal
forward declaration, joins empty lines. No token of the code changes. Files with __LINE__ or an assert stay as they are."""
import re,sys
HEAD=re.compile(r'\s*$|#define \w+|#include |#pragma optimize|(class|struct|enum) [\w:]+;|namespace [\w:]+ \{ ((class|struct) \w+; )+\}')
def tidy(t):
    if re.search(r'__LINE__|ASSERT|#line|#undef',t): return t
    L=t.split('\n'); i=next((k for k,l in enumerate(L) if l.startswith('//')),0)
    if i and all(HEAD.match(l) for l in L[:i]):
        j=i
        while j<len(L) and L[j].startswith('//'): j+=1
        L=L[i:j]+[l for l in L[:i] if l.strip()]+L[j:]
    o=[]; seen=set(); cond=bool(re.search(r'^\s*#\s*(if|el)',t,re.M)); fwd=set()
    for l in L:
        s=l.strip()
        if s.startswith('#define ') and not cond:
            if s in seen: continue
            seen.add(s)
        if re.fullmatch(r'((class|struct|enum) \w+; ?)+',s) and l==l.lstrip():
            q=[x for x in re.findall(r'(?:class|struct|enum) \w+;',s) if x not in fwd]; fwd|=set(q)
            if not q: continue
            l=' '.join(q)
        if not s and o and not o[-1].strip(): continue
        o.append(l)
    return '\n'.join(o)
if __name__=='__main__':
    for p in sys.argv[1:]:
        t=open(p,encoding='utf-8',errors='surrogateescape').read(); n=tidy(t)
        if n!=t: open(p,'w',encoding='utf-8',errors='surrogateescape').write(n); print('tidy',p[-12:])
