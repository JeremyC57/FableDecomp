import re
LETP={'A':'priv','B':'priv','C':'priv','D':'priv','E':'priv','F':'priv','I':'prot','J':'prot','K':'prot','L':'prot','M':'prot','N':'prot','Q':'pub','R':'pub','S':'pub','T':'pub','U':'pub','V':'pub'}
def split(m):
    """mangled member/free function -> (name, scope, letter, thisletter, rest)"""
    if not m.startswith('?'): return None
    # walk qualified name: fragments until '@@' at template depth 0
    i=1; 
    q=re.match(r'\?(\?\$|\?_?[0-9A-Z]|\?_[0-9A-Z])?',m)
    # crude: find first '@@' followed by access letter such that template args balanced
    for x in re.finditer(r'@@(?=[A-Z])',m):
        h=m[:x.start()+2]
        # template depth: count '?$' opens vs. closings is not decidable simply; accept first whose remainder parses as function encoding
        r=m[x.end():]
        if re.match(r'(?:[ABEFIJMNQRUV][A-D][A-Z]|[CDKLST][A-Z]|Y[A-Z])',r) and h.count('?$')<=len(re.findall(r'@@|@(?=@)',h))-0:
            yield_=(h,r)
            return h,r
    return None
def kind(P,X):
    import itertools
    if X.replace('U','V')==P.replace('U','V') and X!=P: return 'key(struct/class)'
    # letters
    n=min(len(P),len(X)); a=0
    while a<n and P[a]==X[a]: a+=1
    b=0
    while b<n-a and P[-1-b]==X[-1-b]: b+=1
    p=P[a:len(P)-b]; x=X[a:len(X)-b]
    if len(p)<=2 and len(x)<=2 and re.search(r'@@[A-Z]?$',P[:a]) and '@@' in P[:a]: return 'letters'
    sp=re.match(r'(\?(?:\?_?[0-9A-Z])?[\w$?]*(?:@[\w$?]+)*?@@)',P)
    def nm(m):
        q=re.match(r'\?(\?_?[0-9A-Z]|\?\$\w+|\w+)@?(.*)',m); return (q.group(1),q.group(2)) if q else (m,'')
    np,rp=nm(P); nx,rx=nm(X)
    if np==nx or (np.startswith('?$') and np[2:]==nx):
        sc=lambda r: re.match(r'((?:\w+@)*)@',r)
        s1,s2=sc(rp),sc(rx)
        if rp.split('@@')[0]==rx.split('@@')[0]: return 'signature'
        return 'same member, other class'
    return 'other name'
