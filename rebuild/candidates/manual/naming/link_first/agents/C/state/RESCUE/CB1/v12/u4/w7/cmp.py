import sys,os
sys.path.insert(0,os.environ['L']+'/t')
from neqx import read
X=os.environ['L']+'/v12/u4/w7/o/'
def f(p):
    S,Y=read(p); d={}
    for y in Y:
        if y[2]>0 and y[3] in(2,3) and S[y[2]][0].startswith('.text') and not y[0].startswith(('.text','$')): d[y[0]]=S[y[2]]
    return d
for a in '009aef60 009af480'.split():
    h=f(X+a+'.h.obj')
    for v in 'ac':
        d=f(X+a+'.%s.obj'%v)
        n=[k[:90] for k in h if k in d and repr(h[k][1:])!=repr(d[k][1:])]
        print(a,v,len(h),len(d),'gone',[k[:60] for k in h if k not in d][:4],'new',[k[:60] for k in d if k not in h][:4],'diff',n[:6])
print(type(next(iter(h.values()))),str(next(iter(h.values())))[:300])
