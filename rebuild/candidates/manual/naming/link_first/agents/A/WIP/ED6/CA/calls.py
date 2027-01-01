"""calls.py A B : calls of every function in the objects of stage A against stage B (count differences)"""
import os,sys,collections
S=os.environ['S']; A=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); sys.argv=['x']; exec(src[:src.index('\nimport re')])
for a in open(A[1]+'/rows').read().split():
    f=funcs(A[1]+'/on/obj/%s.obj'%a); g=funcs(A[2]+'/on/obj/%s.obj'%a)
    for k in g:
        if k in f and len(f[k][1])!=len(g[k][1]) and (f[k][0] is None or f[k][0]!=2 or 'CArray' in k or 1):
            x=collections.Counter(n for _,n in f[k][2]); y=collections.Counter(n for _,n in g[k][2]); print('##',a,k[:110],len(f[k][1]),'v',len(g[k][1]))
            for n in sorted(set(x)|set(y)):
                if x[n]!=y[n] and not n.startswith(('__real','$')): print('   ',x[n],y[n],n[:170])
