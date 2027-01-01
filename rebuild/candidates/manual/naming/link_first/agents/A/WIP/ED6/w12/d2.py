"""w12/d2.py : CScriptBase rows of 12D"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from dlib import *
SW=''.join('#define %s\n'%x for x in 'FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33 FABLE_RETAIL_NSCRIPT FABLE_RETAIL_BASE_OBJECT FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CSYMBOLMAP FABLE_RETAIL_CSYMBOLMAP_SLONGMAP FABLE_RETAIL_SUSPENDABLE_PROCESS FABLE_RETAIL_STLP_VECTOR FABLE_RETAIL_STLP_LIST'.split())
def cut(t,a,b=None): i=t.index(a); return t[:i],t[i:] if b is None else t[t.index(b,i):]
for a,m,flag in (('00cb7b00','OnRegionLoaded','false'),('00cb7b60','OnRegionUnloaded','true')):
    t=get(a); h,_=cut(t,'class CCharStringData { public:')
    out(a,h+SW+'''#include "fable_string.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFuncBase.h"

void CScriptBase::%s(const CCharString& region)
{
    for (std::list<CCountedPointer<CSpawnedFuncBase> >::iterator it = Threads.begin(); it != Threads.end(); ++it) {
        CSpawnedFuncBase* thread = it->Data;
        if (thread->AssociatedRegionName == region)
            thread->SetFuncAsPaused(%s);
    }
}
'''%(m,flag))
out('00f359f0','''// CSpawnedFuncBase::SetFuncAsPaused(bool paused) -- stores whether the thread is paused
// Leaf: ?SetFuncAsPaused@CSpawnedFuncBase@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F359F0, 10 bytes, `ret 4`.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb; +0x28 is FuncPaused. Callers: CScriptBase::OnRegionLoaded 0x00CB7B00, OnRegionUnloaded 0x00CB7B60, OnScriptedEntityActivated 0x00CB8960 and OnScriptedEntityDeactivated 0x00CB88B0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSpawnedFuncBase.h"

void CSpawnedFuncBase::SetFuncAsPaused(bool paused)
{
    FuncPaused = paused;
}
''')
t=get('00cb8930'); i=t.index('#include "fable_compiler.h"')
out('00cb8930',t[:i]+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CScriptBase.h"

void CScriptBase::PostAddScriptedEntities()
{
    EntityScriptBindings.Update();
}
''')
