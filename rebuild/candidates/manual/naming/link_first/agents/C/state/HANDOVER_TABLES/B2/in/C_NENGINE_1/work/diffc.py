"""diffc.py : the copies of usednow.txt that differ from their home: bytes and targets in the kit's object against HEAD's object"""
import sys,os; sys.path.insert(0,os.environ['X']+'/k'); os.chdir(os.environ['X']+'/k')
from prove import read,func
X=os.environ['X']
for l in open(X+'/out/usednow.txt'):
    q=l.split()
    if q[0] not in('old','unused','NEW'): continue
    a=q[1]; s=q[2]; n=dict(secs=read(X+f'/obj/n/{a}.obj')); h=dict(secs=read(X+f'/obj/h/{a}.obj'))
    names=[x[0] for z in n['secs'] for x in z[3] if x[0].startswith(s)]
    s=names[0]; f,g=func(n,s),func(h,s)
    if not g: 
        # same bytes and places under another name at HEAD
        k=(f[0],[r[:2] for r in f[1]]); g2=[x[0] for z in h['secs'] if z[0].startswith('.text') for x in z[3] if func(h,x[0]) and (func(h,x[0])[0],[r[:2] for r in func(h,x[0])[1]])==k]; print(a,s[:90],'kit',len(f[0]),'HEAD: no copy of this name; same bytes under',g2[:2]); continue
    print(a,s[:90],'kit',len(f[0]),'HEAD',len(g[0]),'bytes','same' if f[0]==g[0] else 'DIFFER','targets','same' if [r[2] for r in f[1]]==[r[2] for r in g[1]] else [(x[2][:90],y[2][:90]) for x,y in zip(f[1],g[1]) if x[2]!=y[2]][:3])
