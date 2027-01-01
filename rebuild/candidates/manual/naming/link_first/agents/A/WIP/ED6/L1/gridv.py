import os,sys,re
S=os.environ['S']; N=S+'/lanes/ED2/n1/w/'; r='rebuild/src/compiled/00/89/CGameScriptInterface_GetFurthestWithScriptName_0089a6e0.cpp'
t=open(N+'L1m/'+r).read(); i=t.index('template <class T> FABLE_FORCEINLINE void _Destroy'); j=t.index('using std::vector;\n')+len('using std::vector;\n')
body=t[j:].replace('things._M_start','things.begin()').replace('things._M_finish','things.end()')
V={'a':[], 'b':['VECTOR_DTOR_FORCEINLINE'],'c':['VECTOR_DTOR_FORCEINLINE','DESTROY_DISPATCH_FORCEINLINE'],'d':['VECTOR_DTOR_FORCEINLINE','DESTROY_DISPATCH_FORCEINLINE_FASTCALL'],'e':['DESTROY_DISPATCH_FORCEINLINE']}
for k,v in V.items():
    d=N+'g_'+k+'/'; os.makedirs(os.path.dirname(d+r),exist_ok=True); open(d+'rows','w').write('0089a6e0\n')
    open(d+r,'w').write(t[:i]+''.join('#define FABLE_RETAIL_STLP_%s\n'%x for x in v)+'#include "stlport/fable_containers.h"\n'+body)
