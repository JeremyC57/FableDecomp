// CTCActionUseActivateQuest::OnActionUse(CThing& user) -- base OnActionUse; a live creature user gets the action of activating the def's quest script
// Leaf: ?OnActionUse@CTCActionUseActivateQuest@@UAEXAAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EF600, length 187 bytes. Vtable slot 28 ("vfunc_28" in the catalog), `ret 4`.
// Callees: CTCActionUseBase::OnActionUse @ 0x007EAB90 (qualified; manifest "$E2"), CDefClassBase::GetSubDef<CActivateQuestDef>
// @ 0x007B5680 (on the thing's def, +0x70; manifest instantiation name is a byte twin), CDefStringTable::GetString(long)
// @ 0x009D49B0 on GDefStringTable 0x013CA828, CCreatureAction_ActivateQuest::CCreatureAction_ActivateQuest @ 0x00843F50,
// CThingCreatureBase::SetCurrentAction @ 0x006644F0 (result dropped), ~CBaseIntelligentPointer @ 0x00A01C10,
// ~CCharString @ 0x0099EAE0, ~CCreatureActionBase @ 0x00693EF0, the def's virtual Delete (slot 1).
// Layout: Ego_r.pdb CActivateQuestDef: ScriptName (CDefString index) +0x28, LoadResources +0x2C. CCreatureAction_ActivateQuest
// is PDB 0xC4 bytes with ScriptName +0xB4, LoadResources +0xB8, PObjectToUse +0xB9; retail CCreatureActionBase is 0xA8 (PDB
// 0xB4), so the members sit at +0xA8/+0xAC/+0xAD (the intelligent pointer is unaligned: declared packed).
// Shape: GetSubDef has a same-TU out-slot-only stand-in body, so the out word does not escape and is reused by the
// script-name string (both at esp+0xC); the def is held in ebx and released at the end with no null test (a null def
// returns first); ParentThing is read into a local after the string, so `this` dies there and its register (edi) takes it,
// which also puts the user in esi; the action temporary is passed by reference straight from the ctor's eax and destroyed
// inline with no vtable store (novtable leaf): PObjectToUse, ScriptName, then the base.
// B_STRONG_21 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x007B5680 is called under the home row's own name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#define FABLE_RETAIL_CTCACTIONUSEACTIVATEQUEST_ONACTIONUSE
#define FABLE_RETAIL_CACTIVATEQUESTDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CCREATUREACTION_ACTIVATEQUEST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CActivateQuestDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_ActivateQuest.h"
#include "engine/CTCActionUseActivateQuest.h"

void CTCActionUseActivateQuest::OnActionUse(CThing& user)
{
    CTCActionUseBase::OnActionUse(user);
    CThingCreatureBase* creature = static_cast<CThingCreatureBase*>(&user);
    CDefPointer<const CActivateQuestDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    if (def.Get()) {
        if (creature && !creature->IsDead()) {
            CCharString script_name = def->ScriptName.GetString();
            CThing* object = ParentThing;
            creature->SetCurrentAction(CCreatureAction_ActivateQuest(*creature, object, script_name, def->LoadResources));
        }
    }
}
