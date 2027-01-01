"""t13.py : copies: w/v1.. variants of 007a3bc0, 00ab4690, 007fba20"""
import os,re,glob,shutil
S=os.environ['S']
def rd(a): return open(glob.glob('w/L1m/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]).read(),glob.glob('w/L1m/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0][6:]
def put(v,a,t):
    p='w/%s/%s'%(v,rd(a)[1]); os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w').write(t); open('w/%s/rows'%v,'a').write(a+'\n')
for v in('v1','v2','v3'): shutil.rmtree('w/'+v,ignore_errors=True)
h,_=rd('007a3bc0'); D='#define FABLE_RETAIL_CHITPARAMETERS_CTOR\n'; assert D in h
put('v1','007a3bc0',h.replace(D,D+'#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY\n'))
put('v2','007a3bc0',h.replace(D,D+'#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY\n#define FABLE_RETAIL_STLP_MAP\n'))
g,_=rd('00ab4690'); c=g[:g.index('// Option S')]
u='''#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "engine/CVertexShaderInput.h"
namespace {
CVertexShaderInput* CopyInput(const CVertexShaderInput& input) { return new CVertexShaderInput(input); }
%s}
'''
put('v1','00ab4690',c+u%'void DestroyInput(CVertexShaderInput& input) { input.CVertexShaderInput::~CVertexShaderInput(); }\n')
put('v2','00ab4690',c+u%'template <class T> void ReferenceDestructor(T& object) { object.T::~T(); }\ntemplate void ReferenceDestructor<CVertexShaderInput>(CVertexShaderInput&);\n')
put('v3','00ab4690',c+u%'')
