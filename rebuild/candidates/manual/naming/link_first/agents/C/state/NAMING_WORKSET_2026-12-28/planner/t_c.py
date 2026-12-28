import sys,pickle,collections,re
from gen3 import *
H=how();F=[f for f in H if '/src/' in f and Q.fa(f)]
R={}
for f in F:
    x,_,fl=current(f)
    if x is None:continue
    a=Q.fa(f);fl=flags(a) if fl is None else tuple(fl)
    k=(a,hashlib.md5((x+repr(fl)+HH+repr(DEC.get(a))+''.join(srcfile(p) for p in INCS.findall(x))).encode('utf8','surrogateescape')).hexdigest())
    if k in CA:R[a]=CA[k]
def scope(t):
    """(function token, scope tokens, rest)"""
    if t[0][0]=='i':fn=t[0][1];i=1
    elif t[0][1]=='?$':return 'T',None,None
    else:fn=t[0][1];i=1
    s=[]
    while i<len(t) and t[i]!=('c','@'):s.append(t[i][1]);i+=1
    return fn,tuple(s),t[i:]
n=collections.Counter();ex=collections.defaultdict(collections.Counter)
for f in F:
    a=Q.fa(f);r=R.get(a)
    if not isinstance(r,dict):continue
    W=set(misfit(r))
    for kind,sn,d in [('call',sn,DEC.get(x)) for x,sn in W]+([('own',r['ownname'],DEC[a])] if a in DEC and r['ownname'] and not good(a,r) else []):
        if not d:continue
        if diff(sn,d):c='A gen3'
        else:
            x,y=toks(sn),toks(d)
            if not x or not y:c='unreadable' if sn[0]=='?' and d[0]=='?' else 'C/fastcall name'
            else:
                p,q=scope(x),scope(y)
                if p[1] is None and q[1] is None:c='D both templates'
                elif p[1] is None or q[1] is None:c='D one template'
                elif '?$' in q[1] and '?$' not in p[1]:c='E to class template member'
                elif '?$' in q[1]:c='E template member to template member'
                elif p[:2]==q[:2]:c='B same name, other signature'
                elif p[0]==q[0] and q[1][:len(p[1])]==p[1]:c='C scope added'
                elif p[2]==q[2]:c='F other names, same signature'
                elif len(p[1])==0:c='G free function to member'
                else:c='H rest'
        n[kind,c]+=1;ex[kind,c][sn[:150],d[:150]]+=1
for k,c in n.most_common():print(k,c,'pairs',len(ex[k]))
for k in ex:
    if k[1][0] in 'BCFH':
        print('##',k)
        for (s,d),c in ex[k].most_common(9):print('  ',c,s,'\n       =>',d)
