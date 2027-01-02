# for every vendor object: the landed rows whose own function it holds equal to Fable.exe; greedy choice of units over the rows that share a strong function
import sys,os; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
P={p[-12:-4]:p for p in open('w/J/cpps.txt').read().split()}
V=[a for a,p in P.items() if 0x00c89c00<=int(a,16)<0x00ca6000 or 0x00c06900<=int(a,16)<0x00c08500]
own={}
H={}
for a in V:
    s=open(W+P[a],encoding='latin1').read(); m=re.search(r'#include "[^"]*src/compiled/([^"]*)"',s)
    if m: own[a]=m.group(1)[-12:-4]; continue
    d='w/T11/op2/%s.obj'%a; p=d if os.path.exists(d) else S+'/lanes/ED2/work_C_USED_10/obj/%s.new.obj'%a
    p=p if os.path.exists(p) else S+'/lanes/LK2/lp5/obj/%s.obj'%a
    if not os.path.exists(p): continue
    o=Ob(p); E=set()
    for f in o.fn:
        for h in T.get(f,()):
            if h in P and compare(o,f,h)[0]=='equal': E.add(h)
    H[a]=E
D=collections.defaultdict(set)
for l in open('w/J/vdup.out').read().splitlines()[1:]:
    f=l.split(' ',1)[0]; 
    for a in re.findall(r"'(00[0-9a-f]{6})'",l.split(' home ')[0]): D[f].add(a)
# groups of objects joined by a shared strong function
G=[]
for f,A in D.items():
    A=set(A); 
    for g in [g for g in G if g[0]&A]: A|=g[0]; G.remove(g)
    G.append((A,))
for (A,) in sorted(G,key=lambda g:min(g[0])):
    left=set(A); res=[]
    while left:
        b=max(sorted(A),key=lambda a:len(H.get(a,set())&left)+(0.5 if a in left else 0)); got=H.get(b,set())&left
        if not got: break
        res.append((b,sorted(got))); left-=got
    print(len(A),'rows:',' + '.join('%s {%s}'%(b,' '.join(x[4:] for x in g)) for b,g in res),'| left',' '.join(sorted(left)))
