// Leaf: ??0CCreatureAction_DragonFlight@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z
// CCreatureAction_DragonFlight::CCreatureAction_DragonFlight(CThingCreatureBase&, CThing&, const CCharString&) -- base CCombatActionBase(owner, target, 150, zeroed CSoundPair), FaceTarget set, TurnRate cleared, own vtable, then the animation name handed to the base setter
// Name: Ego_r.pdb and FableWin.pdb, ??0CCreatureAction_DragonFlight@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z (references).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F4D00, length 96 bytes.
// Callees: CCombatActionBase::CCombatActionBase @ 0x00857F30, CCombatActionBase::SetCombatAnimation @ 0x008574D0 (propagated
// manifest label "CTCInGameMenu::SetPDef"; every call site of the landed family passes an animation name).
// Vtable 0x01288544 (rtti-vtables.tsv). CCombatActionBase has 0x114 bytes in Fable.exe (Ego_r.pdb 0x12c), so this class's members stand at +0x114.. (PDB +0x12c..).
// All zero stores are immediates here (no zero register: the compiler's cost model with one zero after the call). `ret 0Ch`: three arguments.
// Class (account C, 2026-12-26): the shared headers in place of the local copies; the class table has retail's 81 slots.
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
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFLIGHT_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFLIGHT_TARGETCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonFlight.h"
CCreatureAction_DragonFlight::CCreatureAction_DragonFlight(CThingCreatureBase& owner, CThing& target, const CCharString& anim_name)
    : CCombatActionBase(owner, target, 150, CSoundPair())
    , FaceTarget(true)
    , TurnRate(0)
{
    SetCombatAnimation(anim_name);
}
