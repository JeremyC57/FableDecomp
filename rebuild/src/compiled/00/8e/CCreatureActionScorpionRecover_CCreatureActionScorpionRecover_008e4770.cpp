// CCreatureAction_ScorpionRecover::CCreatureAction_ScorpionRecover(CThingCreatureBase&) -- combat action with the SWORD_SWING sound pair (action code 150), animation "RECOVER"
// Leaf: ??0CCreatureAction_ScorpionRecover@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E4770, length 119 bytes, `ret 4`. Vtable 0x01286724.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetSoundPair (__fastcall) @ 0x008561A0,
//          CCombatActionBase::CCombatActionBase(owner, actionCode, const CSoundPair&) @ 0x00858030,
//          CCharString::~CCharString @ 0x0099EAE0, CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0
//          (manifest label "CTCInGameMenu::SetPDef" is propagated; the name is the Ego_r/FableWin PDB one).
// Shape: the "SWORD_SWING" literal converts implicitly to a CCharString temporary, the hidden-pointer CSoundPair
//   feeds the base constructor, the string dies after it; then a scoped named CCharString for the animation (its
//   constructor pushes are scheduled above the vtable store, GOTCHAS family wave) and the setter call.
// Identity: the stored vtable 0x01286724 is CCreatureAction_ScorpionRecover (rtti-vtables.tsv); the catalog label
//   "CCreatureAction_GoUnderground" is propagated over the identical body shape. No member of its own is touched.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONRECOVER_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONRECOVER_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ScorpionRecover.h"
CCreatureAction_ScorpionRecover::CCreatureAction_ScorpionRecover(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 150, GetSoundPair(creature, "SWORD_SWING"))
{
    {
        CCharString name("RECOVER", -1);
        SetCombatAnimation(name);
    }
}
