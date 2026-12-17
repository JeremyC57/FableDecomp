// CThingCreatureBase::GetPHeroCombatDef() const -- the creature definition's hero combat def, fetched from the thing's definition manager when the creature def names one (else a null def pointer)
// Leaf: ?GetPHeroCombatDef@CThingCreatureBase@@QBE?AV?$CDefPointer@$$CBVCHeroCombatDef@@@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00663340, 82 bytes, thiscall, result through the hidden pointer, `ret 4`.
// Identity (proven): Ego_r.pdb donor order IsCombatAnimationValid 0x0053E1F0 -> GetPHeroCombatDef 0x0053E2A0 -> ClearCurrentAction
//   0x0053E2D0 matches retail IsCombatAnimationValid 0x006632A0 (landed) -> this row -> ClearCurrentAction 0x006633A0 (landed); the body
//   reads CThingCreatureDef::HeroCombatPCDef through PDef (P5C_DM_2: Ego_r 0x0053E2A0 reads PDef +0xFC then +0x138, the PDB offset of
//   HeroCombatPCDef; engine/CThingCreatureDef.h puts it at retail +0x130, the offset this row reads; the old local model called it HeroCombatDef). The catalog label
//   "CEventKilledCreature::CEventKilledCreature" is wrong. reloc_bindings carries a non-const CDefPointer<CHeroCombatDef> spelling
//   for this address (Ego_r.pdb has CDefPointer<const CHeroCombatDef>) -> Review at landing.
// Callees: CThing::PeekDefinitionManager() const 0x004C7990 (Ego_r.pdb, const CGameDefinitionManager&),
//   CDefinitionManager::GetDef<CHeroCombatDef>(long, CDefPointer<const CHeroCombatDef>*) const 0x006697E0 (engine/CDefinitionManager.h body),
//   the def's virtual Destroy (slot 1).
// Shape: as the landed CThingSwitch::GetSwitchDef 0x0083C1E0: a CDefPointer local filled by the manager and returned by value (the
//   copy's add-ref and the local's release share one null test); the def index is read once and tested `> 0` first.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEROCOMBATDEF
#define FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD   // the GetDef<CHeroCombatDef> copy = its home 0x006697E0 (the re-reading SetDynamicCast)
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CHeroCombatDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CGameDefinitionManager.h"

CDefPointer<const CHeroCombatDef> CThingCreatureBase::GetPHeroCombatDef() const
{
    long index = PDef->HeroCombatPCDef;
    CDefPointer<const CHeroCombatDef> def;
    if (index > 0)
        PeekDefinitionManager().GetDef(index, &def);
    return def;
}