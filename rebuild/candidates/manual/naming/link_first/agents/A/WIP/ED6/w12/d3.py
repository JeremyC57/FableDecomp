"""w12/d3.py : CScriptBase::OnScriptedEntityActivated"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from dlib import *
t=get('00cb8960'); h=t[:t.index('// Plan phase 5 (2026-11-05), CScriptThing wave')]
SW='FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33 FABLE_RETAIL_NSCRIPT FABLE_RETAIL_BASE_OBJECT FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CSYMBOLMAP FABLE_RETAIL_CSYMBOLMAP_SLONGMAP FABLE_RETAIL_SUSPENDABLE_PROCESS FABLE_RETAIL_STLP_VECTOR FABLE_RETAIL_STLP_LIST FABLE_RETAIL_CENTITYSCRIPTBINDINGBASE_CSCRIPTBASE_FRIEND FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29 FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32 FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE FABLE_RETAIL_STLP_SORT_FASTCALL FABLE_RETAIL_CVECTORMAP_SORT FABLE_STLP_OUTOFLINE_UNINIT_COPY FABLE_STLP_OUTOFLINE_UNINIT_FILL_N FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL'.split()
out('00cb8960',h+'''// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB8960, 465 bytes, `ret 0Ch`.
// Callees: LowerBound of the EntityScripts map 0x00CB9840 and of the EntityScriptBindings map 0x00CBA190, CSpawnedFuncBase::SetFuncAsPaused 0x00F359F0,
//   LoadEntityScript 0x00CB7EE0, CCharString::FastCompare 0x009E6530, _M_insert_overflow 0x00CBC850 and std::sort 0x00CBDEF0 of the active scripts, operator delete 0x00BFE9BC.
'''+''.join('#define %s\n'%x for x in SW)+'''#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptThing.h"
#include "engine/CActiveEntityScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CEntityScriptBindingBase.h"

void CScriptBase::OnScriptedEntityActivated(unsigned __int64 entityID, CScriptThing& entity)
{
    CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::iterator it = EntityScripts.Find(entityID);
    if (it != EntityScripts.end())
    {
        CActiveEntityScriptBase* script = it->second.Data;
        if (script->Flags & 1)
            script->SetFuncAsPaused(false);
        else
        {
            script->PEntityScript.Data->Init();
            LoadEntityScript(entityID, *script);
        }
    }
    else
    {
        CCountedPointer<CActiveEntityScriptBase> script = EntityScriptBindings.Find(entity.GetName())->second.Data->CreateActiveEntityScript(entity, entityID);
        EntityScripts.Insert(entityID, script);
        EntityScripts.Update();
        if (script.Data->Flags & 1)
            entity.SetToKillOnLevelUnload(false);
        LoadEntityScript(entityID, *script.Data);
    }
    entity.IncrementScriptCounter();
}
''')
