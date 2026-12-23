import sys,re
from collections import Counter,defaultdict
T=[l.rstrip('\n').split('\t') for l in open(sys.path[0]+'/../tmp/copies.tsv')]
top=set()
c=Counter(t[0] for t in T); order=[f for f,_ in c.most_common()]
K=defaultdict(list)
for t in T:
    f,h,a,v,nc,nh,md,cc,hc,fl=t; cc=cc.split(); hc=hc.split()
    k='other'
    own='??1'+f[3:].split('@@UAEPAXI')[0]+'@@' if f.startswith('??_G') else ''
    if f.startswith('??_G') and any(x.startswith(own) for x in cc) and not any(x.startswith(own) for x in hc): k='G calls own ~X, home expands it'
    elif f.startswith('??_G') and any(x.startswith(own) for x in hc) and not any(x.startswith(own) for x in cc): k='G expands ~X, home calls it'
    elif f.startswith('??_G'): k='G other'
    elif f.startswith('??1'): k='dtor'
    elif f.startswith('??0'): k='ctor'
    elif f.startswith('?Alloc@'): k='Alloc'
    elif '@std@@' in f: k='std'
    K[k].append(t)
for k,L in sorted(K.items(),key=lambda x:-len(x[1])):
    print(k,len(L),'copies',len({t[0] for t in L}),'functions',Counter(t[3] for t in L))
tail=[t for t in T if c[t[0]]<=16]
print('tail (<=16 per fn)',len(tail),len({t[0] for t in tail}))
for k in K:
    L=[t for t in K[k] if c[t[0]]<=16]; print('\n==',k,len(L)); 
    p=Counter((re.sub(r'\?\$?\w+@','',t[0])[:0]+t[3],t[4],t[5],' '.join(re.sub(r'(\?\?1)C\w+@C[QV]_\w+@NScript','\\1<X>',x)[:38] for x in t[7].split())[:120],' | '+' '.join(x[:38] for x in t[8].split())[:120]) for t in L)
    for q,n in p.most_common(9): print('  ',n,q)
