// CCreatureAction_BuildUpBattleCharge::CCreatureAction_BuildUpBattleCharge(CThingCreatureBase& creature, CThing& target) -- CCombatActionBase(creature, target, 140, zeroed CSoundPair), then the combat animation "ST_BATTLE_CHARGE_BUILD_UP"
// Leaf: ??0CCreatureAction_BuildUpBattleCharge@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008ce3f0, 95 bytes, thiscall, `ret 8`.
// Identity (proven): it stores vtable 0x012844E4 (RTTI .?AVCCreatureAction_BuildUpBattleCharge@@) after the CCombatActionBase constructor; Ego_r.pdb ??0CCreatureAction_BuildUpBattleCharge@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z; the animation literal at 0x01284628 is "ST_BATTLE_CHARGE_BUILD_UP"; the two-argument overload (Ego_r.pdb also has a one-argument one, ??0CCreatureAction_BuildUpBattleCharge@@QAE@AAVCThingCreatureBase@@@Z); no direct caller.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30,
//   CCharString::CCharString(const char*, long) 0x0099EBF0, CCombatActionBase::SetCombatAnimation(const CCharString&) 0x008574D0,
//   CCharString::~CCharString 0x0099EAE0.
// Shape (family L076): the landed 0x00908000 constructor -- the CSoundPair temporary zeroed in the frame by its inline
//   constructor, the vtable stored after the base constructor, the name a scoped named CCharString local.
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
#define FABLE_RETAIL_CCREATUREACTION_BUILDUPBATTLECHARGE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BUILDUPBATTLECHARGE_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BuildUpBattleCharge.h"
CCreatureAction_BuildUpBattleCharge::CCreatureAction_BuildUpBattleCharge(CThingCreatureBase& creature, CThing& target)
    : CCombatActionBase(creature, target, 140, CSoundPair())
{
    {
        CCharString name("ST_BATTLE_CHARGE_BUILD_UP", -1);
        SetCombatAnimation(name);
    }
}
