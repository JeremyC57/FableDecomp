import os,sys,re
S=os.environ['S'];C=S+'/tmp1/cps/';A=open(C+'t120.txt').read().split();sys.argv=['x']
from neqx import read
h=lambda n:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n) if isinstance(n,str) else n
def norm(p):
    s,y=read(p);sec=[]
    for k in sorted(s):
        x=s[k]
        if x[0][:6]=='.debug' or x[0]=='.drectve': continue
        sec.append((x[0],bytes(x[1]),sorted(tuple(h(z) for z in q) for q in x[2])))
    return sec,[tuple(h(z) for z in q) for q in y if q[0][:1]!='.' and '\\' not in q[0] and '.cpp' not in q[0]]
d=[];n=0
for a in A:
    x,y=norm(C+'os/%s.obj'%a),norm(C+'ob/%s.obj'%a);n+=len(x[0])
    if x!=y: d.append(a)
print('compared',len(A),'sections',n,'different',len(d),d[:10])
x,y=norm(C+'os/%s.obj'%A[0]),norm(C+'ob/%s.obj'%A[1]);print('control: two different rows are different:',x!=y)
