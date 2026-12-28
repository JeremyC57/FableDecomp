"""lored.py ADDR: take regions out one after the other as long as the function and the copies stay; prints which stay"""
import sys,os,re; sys.path.insert(0,os.environ['L']+'/v12/mv'); from d import *
D0='#ifdef _MSC_VER\n#pragma inline_depth(0)\n#endif\n'; D1='#ifdef _MSC_VER\n#pragma inline_depth()\n#endif\n'
a=sys.argv[1]; F=L+'/v12/mw/src/%s.cpp'%a; t=open(F).read(); fl=open(L+'/v12/mw/flags/'+a).read().split(); p=t.split(D0); leaf=leafof(t)
def mk(out):
    q=[p[0]]
    for j in range(1,len(p)): q.append(p[j].replace(D1,'',1) if j in out else D0+p[j])
    return ''.join(q)
def g(x):
    r=allrun([('w/lr'+a,x,fl,[L+'/v12/mw/inc'])],1)[0]
    return r[1][:200] if isinstance(r[1],str) else (norm(V12+'o/w/lr%s/x.obj'%a,leaf)[0],r[1])
b=g(t); out=set()
al=set(j for j in range(1,len(p)) if 'return;' in p[j].split('\n')[0])
if g(mk(al))==b: out=al; print('all return regions go at once')
else:
    for j in sorted(al):
        if g(mk(out|{j}))==b: out.add(j)
print('out',sorted(out),'left',[j for j in range(1,len(p)) if j not in out],g(mk(out))==b); open(L+'/v12/mw/w_red_%s.cpp'%a,'w').write(mk(out))
