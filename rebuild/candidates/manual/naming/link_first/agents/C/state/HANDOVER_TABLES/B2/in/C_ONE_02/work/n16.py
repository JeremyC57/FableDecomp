"""n16.py : the same try for full specialisations of STLport classes (local_models.py does not see `struct pair<..> {`)"""
from n10h import *
INC='#include "stlport/fable_containers.h"\n'
def sub(a,*L):
    t=rd(p(a))
    for o,n in L: assert t.count(o)==1,(a,o[:70],t.count(o)); t=t.replace(o,n)
    wr(p(a),t)
def span(a,b,e): t=rd(p(a)); i=t.index(b); return t[i:t.index(e,i)+len(e)]
sub('006bf0e0',('namespace std { template <class T0, class T1> struct pair; }\n',INC),(span('006bf0e0','namespace std { template <> struct pair<long','}; }\n'),''))
sub('00762010',('if (points.size() - 1 > 2)','if ((long)(points.size() - 1) > 2)'),(span('00762010','namespace std {\ntemplate <class _Tp> class allocator;','class vector;\n}\n'),'#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE\n'+INC),(span('00762010','namespace std {\ntemplate <> class vector<C3DVector','};\n}\n'),''))
sub('0088c7c0',('namespace std {\ntemplate <class _T1, class _T2> struct pair;\n',INC+'namespace std {\n'),(span('0088c7c0','namespace std { template <> struct pair<long','}; }\n'),''),('a.m_key > b.m_key','a.first > b.first'))
sub('009b8ca0',('namespace std {\ntemplate <class _T1, class _T2> struct pair;\n',INC+'namespace std {\n'),(span('009b8ca0','namespace std { template <> struct pair<unsigned','}; }\n'),''),(span('009b8ca0','extern "C" void* __cdecl malloc','#include "engine/CArray.h"\n'),'#include "engine/CArray.h"\n'))
hd=lambda a:'\n'.join(l for l in rd(p(a)).split('\n') if l.startswith('//'))+'\n'
def lands(a): return rd(W+'rebuild/src/compiled/'+ent[a]['Source']) if a not in K_ROWS else rd(p(a))
K_ROWS=set(open('in/C_ONE_02/rows.txt').read().split())
s=lands('008818a0'); d=[l for l in s.split('\n') if l.startswith('#') and 'INSERT_FILTER' not in l and 'GFLimit' not in l]
for a,f,n in(('00881820','DeleteRadialBlurEntry','RadialBlur'),('00881860','DeleteDisplacementEntry','Displacement')):
    E='CRadialBlurEntry' if n=='RadialBlur' else 'CDisplacementMonochromeEffectColourEntry'
    wr(p(a),hd(a)+'\n'.join(d)+'''

void NScreenEffect::CScreenEffectPriorityStack::%s(void* key, float dur_secs)
{
    CStackEntry* e = static_cast<CStackEntry*>(key);
    %s* n = GFDebugPDynamicCast(e, (%s*)0);
    if (%sKeys.erase(n) > 0) {
        n->fadingout = true;
        n->curdurationcount = 0;
        n->durationcount = (long)(dur_secs * CMainGameComponent::GetConstantFPS());
    }
}
'''%(f,E,E,n))
s=lands('00b3b6d0'); i=s.index('#define'); j=s.index('void CEngineResourceManager::')
wr(p('00b3b5d0'),hd('00b3b5d0')+s[i:j]+'''void CEngineResourceManager::SetupVertexShaderResource(EShaderBankNo bank, const CCharString& name, const _D3DVERTEXELEMENT9* declaration, EVertexType format)
{
    CShaderDataBank* shaderBank = &VShaderBanks[bank];
    shaderBank->OpenReadOnly(name, 0x48);
    VShaderResources[bank] = NEngineInternal::GPShaderRenderManager->CreateResource();
    VShaderResources[bank]->OpenShaderBank(shaderBank);
    VShaderResources[bank]->SetVertexShaderDeclaration(declaration);
    VShaderResources[bank]->SetVertexFormat(format);
}
''')
def cutc(a,keep,add):
    L=rd(p(a)).split('\n'); k=next(i for i,l in enumerate(L) if not l.startswith('//')); C=L[:k]; assert keep<k; wr(p(a),'\n'.join(C[:keep]+add+L[k:]))
C=rd(p('00881820')).split('\n'); cutc('00881820',next(i for i,l in enumerate(C) if l.startswith('// Retail model')),['// Text: the shared headers, as in the landed sibling DeleteScreenFilterEntry 0x008818A0.'])
C=rd(p('00881860')).split('\n'); cutc('00881860',next(i for i,l in enumerate(C) if l.startswith('// Retail model')),['// Text: the shared headers, as in the landed sibling DeleteScreenFilterEntry 0x008818A0.'])
for a in('00881820','00881860'):
    t=rd(p(a)); L=[l for l in t.split('\n') if not l.startswith(('// Plan phase 3','// Naming wave 18','//   inline static accessor'))]; wr(p(a),'\n'.join(L))
cutc('00b3b5d0',4,['// Text: the shared headers, as in the landed overload 0x00B3B6D0 of the same function.'])
