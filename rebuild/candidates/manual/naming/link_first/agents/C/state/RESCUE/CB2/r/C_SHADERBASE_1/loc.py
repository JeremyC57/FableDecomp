exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SHADERBASE_1/cls.py').read().split('import collections')[0])
INC='''// CShaderBase, CVertexShader and CPixelShader are the shared classes; the constructor and the destructor of CShaderBase are protected in both PDBs.
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_DATA
#include "engine/CVertexShader.h"
#define FABLE_RETAIL_CPIXELSHADER
#define FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_DATA
#include "engine/CPixelShader.h"
'''
import sys
for a,(k,s) in out.items():
    if k!='local': continue
    L_=txt(fs[a]).split('\n'); o=[]; i=0; ins=False; rem=[]
    names=('CVertexShaderData','CPixelShaderData','CShaderBase','CVertexShader','CPixelShader')
    if a=='00b870a0': names=('CShaderBase',)
    while i<len(L_):
        m=re.match(r'^(class|struct)\s+(\w+)\b[^;]*$',L_[i])
        if m and m[2] in names:
            if not ins: o+=(['#define FABLE_RETAIL_CSHADERBASE_PROTECTED','#include "engine/CShaderBase.h"'] if a=='00b870a0' else INC.rstrip('\n').split('\n')); ins=True
            while not L_[i].startswith('};'): i+=1
            i+=1; rem.append(m[2]); continue
        o.append(L_[i]); i+=1
    open(R+'e/%s.cpp'%a,'w',encoding='latin-1').write('\n'.join(o)); print(a,rem)
