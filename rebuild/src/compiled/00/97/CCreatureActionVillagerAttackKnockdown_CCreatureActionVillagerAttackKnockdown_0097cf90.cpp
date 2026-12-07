// CCreatureAction_VillagerAttackKnockdown::CCreatureAction_VillagerAttackKnockdown(CThingCreatureBase& creature, CThingCreatureBase& target, bool blockable) -- CCombatActionBase(creature, target, 150, GetSoundPair(creature, 0)), then the vtable and Blockable
// Leaf: ??0CCreatureAction_VillagerAttackKnockdown@@QAE@AAVCThingCreatureBase@@0_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0097CF90, 96 bytes, thiscall; vtable 0x01298F74.
// Name: Ego_r.pdb 0x009A2B60 + FableWin.pdb 0x02C75030 (public, user-declared); the reference form is already bound (binder line, witness 0x00908A20).
// Port + respell (agent BEH46, 2026-12-07, run uVK; landing beh45 ruling 2; drafted by BEH45, held_vk): was the made-up pointer form
//   ??0CCreatureAction_VillagerAttackKnockdown@@QAE@PAVCThingCreatureBase@@PAVCThing@@_N@Z over a row-local class (BEH44 NAME_FIXES); now the reference form on
//   the shared action header (VIRTUAL_MODEL + the landed declaration-only _CTOR, BEH44 uK3) defined out of line. Callees ??0CCharString@@QAE@PBDJ@Z 0x0099EBF0,
//   the protected static ?GetSoundPair@CCombatActionBase@@KI?AVCSoundPair@@ABVCThingCreatureBase@@ABVCCharString@@@Z 0x008561A0,
//   ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z 0x00857F30, ??1CCharString@@QAE@XZ 0x0099EAE0. The emitted vftable 0x01298F74
//   binds slot 11 Clone 0x0097D1C0 and slot 29 IsBlockable 0x0097D0E0, respelt in this run; the NATURAL_TAIL opt-in keeps the three rows' class identical.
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
#define FABLE_RETAIL_CCREATUREACTION_VILLAGERATTACKKNOCKDOWN_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_VILLAGERATTACKKNOCKDOWN_CTOR
#define FABLE_RETAIL_CCREATUREACTION_VILLAGERATTACKKNOCKDOWN_NATURAL_TAIL   // landing beh45 ruling 2: the tail bytes are padding, not a member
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
#include "engine/CCreatureAction_VillagerAttackKnockdown.h"

CCreatureAction_VillagerAttackKnockdown::CCreatureAction_VillagerAttackKnockdown(CThingCreatureBase& creature, CThingCreatureBase& target, bool blockable)
    : CCombatActionBase(creature, target, 150, GetSoundPair(creature, 0))
    , Blockable(blockable)
{
}
