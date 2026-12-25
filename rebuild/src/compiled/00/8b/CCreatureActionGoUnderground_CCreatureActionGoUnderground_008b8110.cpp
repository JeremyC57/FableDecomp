// CCreatureAction_GoUnderground::CCreatureAction_GoUnderground(CThingCreatureBase&) -- combat action with an unnamed sound pair (action code 220), animation "GO_UNDERGROUND"
// Leaf: ??0CCreatureAction_GoUnderground@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B8110, length 116 bytes, `ret 4`. Vtable 0x0127A894.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetSoundPair (__fastcall) @ 0x008561A0,
//          CCombatActionBase::CCombatActionBase(owner, actionCode, const CSoundPair&) @ 0x00858030,
//          CCharString::~CCharString @ 0x0099EAE0, CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0
//          (manifest label "CTCInGameMenu::SetPDef" is propagated; the name is the Ego_r/FableWin PDB one).
// Shape: the sound name is a NULL pointer converted implicitly (`push -1 ; push 0`), the hidden-pointer CSoundPair
//   feeds the base constructor, the string dies after it; then a scoped named CCharString for the animation (its
//   constructor pushes are scheduled above the vtable store, GOTCHAS family wave) and the setter call.
// Layout: engine/CCreatureAction_GoUnderground.h is the PDB build; this constructor touches no member of its own.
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
#define FABLE_RETAIL_CCREATUREACTION_GOUNDERGROUND_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_GOUNDERGROUND_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_GoUnderground.h"
CCreatureAction_GoUnderground::CCreatureAction_GoUnderground(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 220, GetSoundPair(creature, static_cast<const char*>(0)))
{
    {
        CCharString name("GO_UNDERGROUND", -1);
        SetCombatAnimation(name);
    }
}
