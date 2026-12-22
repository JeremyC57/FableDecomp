// Leaf: ?OnScriptedEntityActivated@
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENTITYSCRIPTBINDINGBASE_PUBLIC_CREATE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_FIND_LAST_LOCAL
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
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
            script->PEntityScript->Init();
            LoadEntityScript(entityID, *script);
        }
    }
    else
    {
        CCountedPointer<CActiveEntityScriptBase> script = EntityScriptBindings.Find(entity.GetName())->second->CreateActiveEntityScript(entity, entityID);
        EntityScripts.Insert(entityID, script);
        EntityScripts.Update();
        if (script->Flags & 1)
            entity.SetToKillOnLevelUnload(false);
        LoadEntityScript(entityID, *script);
    }
    entity.IncrementScriptCounter();
}
