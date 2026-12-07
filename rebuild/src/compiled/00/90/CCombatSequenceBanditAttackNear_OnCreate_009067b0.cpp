// CCombatSequence_BanditAttackNear::OnCreate() -- queue a CCreatureAction_InterruptableNearAttack and a CCreatureAction_LeapBack (both inline ctors expanded) for the
//   sequence's creature and target (one CCombatAction local reused), then the base OnCreate
// Retail: Fable.exe (TLC, VC7.1) @ 0x009067B0, 230 bytes (240 with padding), thiscall, plain `ret`.
// Leaf: ?OnCreate@CCombatSequence_BanditAttackNear@@UAEXXZ
// Identity (proven): slot 1 (OnCreate) of the CCombatSequence_BanditAttackNear vftable; Ego_r.pdb + FableWin.pdb ?OnCreate@CCombatSequence_BanditAttackNear@@UAEXXZ
//   (the landed self, unchanged; the HEAD Leaf line was the bare prefix `OnCreate`).
// Callees: operator new 0x00BFEA1A; ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z 0x00857F30 twice, under the inline
//   CCreatureAction_InterruptableNearAttack ctor (FableWin, one PDB; vtable 0x01262D94, priority 150) and the inline CCreatureAction_LeapBack ctor (Ego_r + FableWin
//   ??0CCreatureAction_LeapBack@@QAE@AAVCThingCreatureBase@@0@Z; vtable 0x01263024, priority 50); CCountedPointer<CCombatActionBase>::Reset 0x00905FD0,
//   ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z 0x008B0B10, ?OnCreate@CCombatSequenceBase@@UAEXXZ 0x008B0650, the count block's deleter and
//   operator delete 0x00BFE9BC.
// Port (agent BEH48, 2026-12-07, run uNA2; landing beh46 ruling 2): onto the shared headers, the uOC2 0x00908C80 form -- engine/CCombatSequence_BanditAttackNear.h
//   (_VIRTUAL_MODEL) over CCombatSequenceBase.h (_ACCESSORS), CCombatAction.h, CCreatureAction_InterruptableNearAttack.h and CCreatureAction_LeapBack.h (_VIRTUAL_MODEL +
//   _INLINE_CTOR each). Was: row-local SCountBlock / CCountedPointer / CCombatSequenceBase / action models (made-up ?Reset@CCountedPointer@@QAEXPAVCCombatActionBase@@@Z).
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
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCREATUREACTION_LEAPBACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_LEAPBACK_INLINE_CTOR
#define FABLE_RETAIL_CCOMBATSEQUENCE_BANDITATTACKNEAR_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_LeapBack.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_BanditAttackNear.h"

void CCombatSequence_BanditAttackNear::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_InterruptableNearAttack(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_LeapBack(GetCreature(), GetTarget()));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
