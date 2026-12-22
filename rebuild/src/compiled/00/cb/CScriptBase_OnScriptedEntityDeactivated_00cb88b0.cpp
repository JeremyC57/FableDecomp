// CScriptBase::OnScriptedEntityDeactivated(unsigned __int64 entityID, CScriptThing& entity, bool removing) -- an entity with an active entity script was deactivated: either flag the script to be killed (removal of a kill-on-removal script) or mark it deactivated and save it, then drop the entity's script count
// Leaf: ?OnScriptedEntityDeactivated@CScriptBase@@QAEX_KAAVCScriptThing@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB88B0, length 128 bytes.
// Callees: the map's LowerBound(const unsigned __int64&) @ 0x00CB9840 (manifest names the CANavQuadTreeNode*
// instantiation: byte-identical body), the active script's bool setter at +0x28 @ 0x00F359F0 (manifest says
// CTCPhysicsNavigator::EnableNavigator: a propagated byte-twin; descriptive name here), CScriptBase::SaveEntityScript
// @ 0x00CB83D0, CScriptThing::DecrementScriptCounter (vtable slot 73, +0x124).
// Form: the shared headers instead of row-local models.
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
