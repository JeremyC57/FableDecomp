"""need.py: classes whose definition does not declare what retail's class declares. missing(D, class, v) -> (missing canonical names, extra virtual names)"""
import re,edit
def state(body,cls,v,cache={}):
    dl=v.decl(cls)
    if dl is None: return None
    k=(cls,hash(body))
    if k in cache: return cache[k]
    t='{'+body+'}'; s,it=edit.items(t,0,len(t)-1); short=cls.split('::')[-1]; have=[]; 
    for x in it:
        if x[0]!='member': continue
        n=edit.fname(s[x[1]:x[2]])
        if n: have.append((n,edit.nargs(s[x[1]:x[2]]),bool(re.search(r'\bvirtual\b',s[x[1]:x[2]].split('(')[0])),' '.join(s[x[1]:x[2]].split())))
    want=[(m['name'],len(edit.split(m['key'][1])),m) for m,k2,w in dl if k2]
    hs={(n,a) for n,a,_,_ in have}; ws={(n,a) for n,a,_ in want}
    r=([w[0] for w in want if (w[0],w[1]) not in hs],[n for n,a,vi,_ in have if vi and (n,a) not in ws and not n.startswith('~')])
    cache[k]=r; return r
