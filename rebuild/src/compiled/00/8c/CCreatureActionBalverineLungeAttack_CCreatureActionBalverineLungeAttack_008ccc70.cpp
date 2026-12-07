// CCreatureAction_BalverineLungeAttack::CCreatureAction_BalverineLungeAttack(CThingCreatureBase&, CThingCreatureBase&) -- CCombatActionBase(creature,
//   target, 150, a zero CSoundPair), then the class vtable
// Leaf: ??0CCreatureAction_BalverineLungeAttack@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CCC70, 58 bytes, `ret 8`. PDB spelling Ego_r 0x009041F0 + FableWin 0x029F74B0. Vtable 0x01283A54,
//   ??_7CCreatureAction_BalverineLungeAttack@@6B@ (every slot as retail: the header's VIRTUAL_MODEL overrides 4 / 11 / 12 / 19 / 74 / 81).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30.
// Port + respell (agent BEH42, run uBL): was the row-local CSoundPair / CCombatActionBase / one-slot class models and the pointer-form self
//   ??0CCreatureAction_BalverineLungeAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z; now engine/CCreatureAction_BalverineLungeAttack.h
//   (_VIRTUAL_MODEL + the new add-only _CTOR) on the landed BanditKingAttack ctor 0x008C9410 prelude (the SummonerSummonInto MELEE branch).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_BALVERINELUNGEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINELUNGEATTACK_CTOR
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_BalverineLungeAttack.h"

CCreatureAction_BalverineLungeAttack::CCreatureAction_BalverineLungeAttack(CThingCreatureBase& creature, CThingCreatureBase& target)
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
}
