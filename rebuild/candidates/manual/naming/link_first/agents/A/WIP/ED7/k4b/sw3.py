from sw import *; import sw
A='    for (unsigned long i = 0; i < layer_count; ++i) {\n'; assert h.count(A)==1; C='class CCompositeBlendDesc'
def t(pre='',inn='',glob=''):
    x=h.replace(A,pre+A+inn); j=x.index('namespace NEngineInternal { extern CEngineResourceManager'); return x[:j]+glob+x[j:]
GL='inline long Id(long x) { long y = x; return y; }\n'
for n in range(1,5): print('before loop',n,run(ALL,text=t(pre='    Id(1);\n'*n,glob=GL)),flush=True)
for n in range(1,5): print('in loop',n,run(ALL,text=t(inn='        Id(i);\n'*n,glob=GL)),flush=True)
for n in (1,2,3): print('globals',n,run(ALL,text=t(glob=''.join('extern long Xg%d; inline long Gx%d(long a) { return a + Xg%d; }\n'%(k,k,k) for k in range(n)))),flush=True)
