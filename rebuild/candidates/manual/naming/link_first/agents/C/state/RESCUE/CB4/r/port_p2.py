import re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; O=L+'r/R2P2.orig/'; D=L+'in/C_R2PLAIN_2/src/'
def cut(t,h,new=''):
    i=t.index(h); k=t.index('{',i); d=0
    for j in range(k,len(t)):
        d+=(t[j]=='{')-(t[j]=='}')
        if d==0: break
    return t[:i]+new+t[t.index('\n',j)+1:]
PI='#include "engine/CRuntimeScriptedEntityPersist.h"\n'
for r in ('00cba750','00cbbeb0','00cbb9d0'):
    t=open(O+r+'.cpp').read(); t=cut(t,'class CCharString {'); t=cut(t,'namespace NScript { class CRuntimeScriptedEntityPersist {',PI); open(D+r+'.cpp','w').write(t)
t=open(O+'00cbbe50.cpp').read(); t=cut(t,'class CCharString {'); t=cut(t,'namespace NScript { class CRuntimeScriptedEntityPersist {',PI); open(D+'00cbbe50.cpp','w').write(t)
t=open(O+'00cbc2b0.cpp').read(); t=cut(t,'namespace NScript { class CRuntimeScriptedEntityPersist {',PI); open(D+'00cbc2b0.cpp','w').write(t)
DM='''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
'''
open(L+'r/p2dm.txt','w').write(DM)
t=open(O+'00b23ec0.cpp').read(); t=cut(t,'class CEngineScreenEffectColourFilter {','#define FABLE_RETAIL_CENGINESCREENEFFECTCOLOURFILTER\n#define FABLE_RETAIL_CENGINESCREENEFFECTCOLOURFILTER_MEMBERS\n#include "engine/CEngineScreenEffectColourFilter.h"\n'); open(D+'00b23ec0.cpp','w').write(t)
t=open(D+'00b23ec0.cpp').read()
i=t.index('void CEngine::SetScreenColourFilter(')
t=t[:i]+'''// FableWin.pdb ?SetFilterSettings@CEngineScreenEffectColourFilter@@QAEXABVCEngineColourFilterSettings@@@Z; retail expands it here.
inline void CEngineScreenEffectColourFilter::SetFilterSettings(const CEngineColourFilterSettings& settings)
{
    if (!ForceColourFilter)
        Settings = settings;
}

void CEngine::SetScreenColourFilter(const CEngineColourFilterSettings& filter)
{
    NEngineInternal::GPScreenEffectColourFilter->SetFilterSettings(filter);
}
'''
open(D+'00b23ec0.cpp','w').write(t)
DM+='''#include <string.h>
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
struct CDefinitionManagerTypes : CDefinitionManager { typedef CDefClassInfo CClassInfo; };   // the protected nested type
typedef CDefinitionManagerTypes::CClassInfo CDefClassInfo;
'''
for r in ('009b91f0','009b9490'):
    t=open(O+r+'.cpp').read(); t=t.replace('class CDefinitionManager { public: class CDefClassInfo; };\n',DM).replace('CDefinitionManager::CDefClassInfo','CDefClassInfo')
    open(D+r+'.cpp','w').write(t)
t=open(O+'009b77b0.cpp').read(); t=cut(t,'class CCharString {'); t=cut(t,'class CDefinitionManager {',DM).replace('CDefinitionManager::CDefClassInfo','CDefClassInfo').replace('class CDefClassBase;\n',''); 
open(D+'009b77b0.cpp','w').write(t)
t=open(O+'009b9490.cpp').read(); i=t.index('class CDefinitionManager {')
t=t[:i]+'''#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
'''+DM+'''#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, CDefClassInfo> CDefClassInfoPair;

template void __fastcall std::sort<CDefClassInfoPair*, CKeyPairCompareLess<unsigned long, CDefClassInfo> >(CDefClassInfoPair*, CDefClassInfoPair*, CKeyPairCompareLess<unsigned long, CDefClassInfo>);
'''
open(D+'009b9490.cpp','w').write(t)
t=open(O+'00f344c0.cpp').read(); t=cut(t,'class CDefClassBase {','#define FABLE_RETAIL_DEF_CLASS_BASE\n#include "engine/CDefClassBase.h"\n')
t=t.replace('    unsigned char _pad0[0x24];                  // +0x04 CDefClassBase members, untouched here\n','')
open(D+'00f344c0.cpp','w').write(t)
