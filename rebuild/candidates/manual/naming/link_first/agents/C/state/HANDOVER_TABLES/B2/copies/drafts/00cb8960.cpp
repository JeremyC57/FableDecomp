// CScriptBase::OnScriptedEntityActivated(unsigned __int64 entityID, CScriptThing& entity) -- an entity with a script binding was activated: revive its existing active entity script, or create one through the binding filed under the entity's name, file it in EntityScripts and load it; then bump the entity's script count
// Leaf: ?OnScriptedEntityActivated@CScriptBase@@QAEX_KAAVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: the engine/CCountedPointer.h include moved up to the header include (the header needs it first).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pItem->DeleteFunc are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB8960, length 465 bytes (`ret 0Ch`, no EH frame).
// PDB: ?OnScriptedEntityActivated@CScriptBase@@QAEX_KAAVCScriptThing@@@Z (sibling of the landed
// OnScriptedEntityDeactivated 0x00CB88B0). The catalog label "CScriptBase::AttachNavigator" is a forge autoname.
// Callees: the EntityScripts map's LowerBound(const unsigned __int64&) 0x00CB9840, the active script's bool setter
// 0x00F359F0 (manifest "CTCPhysicsNavigator::EnableNavigator", a propagated byte-twin), CScriptBase::LoadEntityScript
// 0x00CB7EE0, the binding map's LowerBound 0x00CBA190, CCharString::FastCompare 0x009E6530, the active-script vector's
// _M_insert_overflow 0x00CBC850, SGI sort 0x00CBDEF0 (__fastcall, empty comparator by value), operator delete
// 0x00BFE9BC; virtuals: CScriptThing::GetName (slot 1), SetToKillOnLevelUnload (slot 70), IncrementScriptCounter
// (slot 72); the binding's slot 1 (creates the active script, counted pointer returned by hidden pointer); the
// active script's PEntityScript slot 2.
// Layout: engine/CScriptBase.h with the typed members (EntityScripts +0x08, EntityScriptBindings +0x18), as the landed sibling 0x00CB88B0.
// Shape: CVectorMap::Insert(key, value) is expanded (the push_back in it too); the growth call homes the __false_type tag in the entity
//   argument slot; the inline Update re-reads Dirty right after the store.
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY            // the growth 0x00CBC850 calls 0x00CBA3E0 / 0x00CBA420 / 0x00CBB1B0 (__fastcall)
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CENTITYSCRIPTBINDINGBASE_CSCRIPTBASE_FRIEND
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptThing.h"
#include "engine/CActiveEntityScriptBase.h"
#include "engine/CEntityScriptBindingBase.h"
#include "engine/CEntityScriptBase.h"

void CScriptBase::OnScriptedEntityActivated(unsigned __int64 entityID, CScriptThing& entity)
{
    typedef CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > CEntityScriptMap;
    CEntityScriptMap::iterator it = EntityScripts.Find(entityID);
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
        CEntityScriptBindingBase* binding = EntityScriptBindings.Find(entity.GetName())->second.Data;
        CCountedPointer<CActiveEntityScriptBase> script = binding->CreateActiveEntityScript(entity, entityID);
        EntityScripts.Insert(entityID, script);
        EntityScripts.Update();
        if (script.Data->Flags & 1)
            entity.SetToKillOnLevelUnload(false);
        LoadEntityScript(entityID, *script.Data);
    }
    entity.IncrementScriptCounter();
}
