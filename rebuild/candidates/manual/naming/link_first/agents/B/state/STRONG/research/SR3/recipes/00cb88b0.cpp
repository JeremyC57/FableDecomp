// Leaf: ?OnScriptedEntityDeactivated@
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptThing.h"
#include "engine/CActiveEntityScriptBase.h"

void CScriptBase::OnScriptedEntityDeactivated(unsigned __int64 entityID, CScriptThing& entity, bool removing)
{
    CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::iterator it = EntityScripts.Find(entityID);
    if (it != EntityScripts.end())
    {
        CActiveEntityScriptBase* script = it->second.Data;
        if (removing && (script->Flags & 1))
            script->SetFuncAsPaused(true);
        else
        {
            script->StopRunning = true;
            SaveEntityScript(entityID, *script);
        }
        entity.DecrementScriptCounter();
    }
}
