"""cmp1.py ROW OBJ : own function against Fable.exe (bytes, targets as in obj/n), each other function against obj/n and its home"""
import sys,os
HERE0=os.getcwd(); sys.path.insert(0,os.environ['X']+'/k'); os.chdir(os.environ['X']+'/k')
from copyhome import *
X1=os.environ['X']; r,o=sys.argv[1:3]; o=os.path.join(HERE0,o)
A,B=dict(secs=read(X1+f'/obj/n/{r}.obj')),dict(secs=read(o)); D0=D.get(r,{}).get('right') or P.get(r+'#self'); me=selfname(r,B,[D0]); f=func(B,me); e,t=retail(r,f); g=func(A,selfname(r,A,[D0]))
ta,tb=[z[2] for z in g[1] if z[2][:1]!='$'],[z[2] for z in f[1] if z[2][:1]!='$']; print(r,'own',len(f[0]),'EQUAL' if e else 'DIFFERS','targets',"same" if ta==tb else [q for q in zip(ta,tb) if q[0]!=q[1]][:4])
a,b=fns(A),fns(B); print('  gone',sorted(set(a)-set(b))); print('  new',sorted(set(b)-set(a)))
for s in sorted(b):
    if s==me: continue
    h=hom(s); q=func(B,s); ok=[x for x in h if retail(x,q)[0]]; ch=s not in a or a[s][0]!=b[s][0]
    if (h and not ok) or ch: print('  ','changed' if ch else 'as in the kit',s[:110],len(q[0]),'home',sorted(h),'EQUAL' if ok else 'DIFFERS' if h else 'no home')
