// Leaf: ??0CCreatureAction_DragonRetreat@@QAE@AAVCThingCreatureBase@@ABVCCharString@@@Z
// CCreatureAction_DragonRetreat::CCreatureAction_DragonRetreat(CThingCreatureBase*, const CCharString&) -- base CCombatActionBase(owner, 250, zeroed CSoundPair), own vtable, then the animation name handed to the base setter; the class adds no data
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F4EF0, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase @ 0x00858030, CCombatActionBase::SetCombatAnimation @ 0x008574D0 (propagated
// manifest label "CTCInGameMenu::SetPDef"; every call site of the landed family passes an animation name).
// Vtable 0x0128868C (rtti-vtables.tsv). Retail CCombatActionBase is 0x114 bytes (PDB 0x12c), so this class's
// members sit at +0x114.. (PDB +0x12c..) and `this` is modelled locally; member names are the Ego_r.pdb names.
// `ret 8`: two arguments.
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
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_DRAGONRETREAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_DRAGONRETREAT_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonRetreat.h"
CCreatureAction_DragonRetreat::CCreatureAction_DragonRetreat(CThingCreatureBase& owner, const CCharString& animName)
    : CCombatActionBase(owner, 250, CSoundPair())
{
    SetCombatAnimation(animName);
}
