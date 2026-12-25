// CCreatureAction_BlockCounter::CCreatureAction_BlockCounter(CThingCreatureBase& creature, CThingCreatureBase& target) -- CCombatActionBase(creature, target, 150, zeroed CSoundPair), then the combat animation "BLOCK_COUNTER_ATTACK"
// Leaf: ??0CCreatureAction_BlockCounter@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00855c40, 95 bytes, thiscall, `ret 8`.
// Identity (proven): it stores vtable 0x01276324 (RTTI .?AVCCreatureAction_BlockCounter@@) after the CCombatActionBase constructor; Ego_r.pdb ??0CCreatureAction_BlockCounter@@QAE@AAVCThingCreatureBase@@0@Z; the animation literal at 0x01276468 is "BLOCK_COUNTER_ATTACK"; caller CTCCombat::SetStruck 0x00734C60.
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
#define FABLE_RETAIL_CCREATUREACTION_BLOCKCOUNTER_VIRTUAL_MODEL
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BlockCounter.h"
CCreatureAction_BlockCounter::CCreatureAction_BlockCounter(CThingCreatureBase& creature, CThingCreatureBase& target)
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
    {
        CCharString name("BLOCK_COUNTER_ATTACK", -1);
        SetCombatAnimation(name);
    }
}
