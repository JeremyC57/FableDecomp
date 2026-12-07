// CCombatSequence_VillagerNearAttack::OnCreate() -- queue an interruptable near attack (code 150) and a villager back-off for the sequence's creature and target, then the base OnCreate
// Retail: Fable.exe (TLC, VC7.1) @ 0x00908C80, 211 bytes, thiscall, plain `ret`.
// Leaf: ?OnCreate@CCombatSequence_VillagerNearAttack@@UAEXXZ
// Identity (proven): slot 1 (OnCreate) of CCombatSequence_VillagerNearAttack vftable 0x01279CBC; FableWin.pdb ?OnCreate@CCombatSequence_VillagerNearAttack@@UAEXXZ.
// Callees: operator new 0x00BFEA1A (0x114 x2), the inline CCreatureAction_InterruptableNearAttack ctor (CCombatActionBase::CCombatActionBase 0x00857F30
//   with priority 150 and a zeroed CSoundPair, vtable 0x01262D94), ??0CCreatureAction_VillagerBackOff@@QAE@AAVCThingCreatureBase@@0@Z 0x0097D050
//   (out of line; Ego_r + FableWin; bound, witness 0x00908810), Reset 0x00905FD0, PushAction 0x008B0B10 x2, CCombatSequenceBase::OnCreate 0x008B0650.
// Port (agent BEH46, 2026-12-07, run uOC2; landing beh45 ruling 1, the uLC2 binders): onto the shared headers (the BEH44 uBA route) --
//   engine/CCombatSequence_VillagerNearAttack.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb
//   GetCreature / GetTarget references and ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z), engine/CCombatAction.h and the new engine/CCreatureAction_InterruptableNearAttack.h (_VIRTUAL_MODEL + _INLINE_CTOR) and CCreatureAction_VillagerBackOff.h (_VIRTUAL_MODEL + the new declaration-only _CTOR).
//   Was: the row-local action / CCountedPointer / CCombatSequenceBase models (made-up binders ?AddAction@CCombatSequenceBase@@QAEXABUCCountedPointer@@@Z and ??0CCombatAction_0097d050@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z; T3 nf287).
// The new action header is hand-written (no generated header for the class); its ??_G COMDAT is the row 0x006F7F90 respelt in this run.
// Pick-any: FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA makes the emitted ReleaseData<CCombatActionBase> copy symeq to its owner 0x0085A640.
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
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_INLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_VILLAGERBACKOFF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_VILLAGERBACKOFF_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_VILLAGERNEARATTACK_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_InterruptableNearAttack.h"
#include "engine/CCreatureAction_VillagerBackOff.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_VillagerNearAttack.h"

void CCombatSequence_VillagerNearAttack::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_InterruptableNearAttack(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_VillagerBackOff(GetCreature(), GetTarget()));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
