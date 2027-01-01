// CScriptBase::OnScriptedEntityActivated(unsigned __int64 entityID, CScriptThing& entity) -- an entity with a script binding was activated: revive its existing active entity script, or create one through the binding filed under the entity's name, file it in EntityScripts and load it; then bump the entity's script count
// Leaf: ?OnScriptedEntityActivated@CScriptBase@@QAEX_KAAVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB8960, 465 bytes, `ret 0Ch`.
// Callees: LowerBound of the EntityScripts map 0x00CB9840 and of the EntityScriptBindings map 0x00CBA190, CSpawnedFuncBase::SetFuncAsPaused 0x00F359F0,
//   LoadEntityScript 0x00CB7EE0, CCharString::FastCompare 0x009E6530, _M_insert_overflow 0x00CBC850 and std::sort 0x00CBDEF0 of the active scripts, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENTITYSCRIPTBINDINGBASE_CSCRIPTBASE_FRIEND
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "stlport/fable_containers.h"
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
