// CCombatSequence_BanditAttackSide::OnCreate() -- queue a new CCreatureAction_MidAttackSide for the sequence's creature and target, then the base OnCreate
// Retail: Fable.exe (TLC, VC7.1) @ 0x009062A0, 130 bytes, thiscall, plain `ret`.
// Leaf: ?OnCreate@CCombatSequence_BanditAttackSide@@UAEXXZ
// Identity (proven): slot 1 (OnCreate) of CCombatSequence_BanditAttackSide vftable 0x0127926C; Ego_r.pdb + FableWin.pdb ?OnCreate@CCombatSequence_BanditAttackSide@@UAEXXZ (the row's landed Leaf).
// Callees: operator new 0x00BFEA1A; CCreatureAction_MidAttackSide ctor 0x008B8200 (Ego_r + FableWin reference form; new declaration-only _CTOR in the _PROTOTYPE class); CCountedPointer<CCombatActionBase>::Reset 0x00905FD0,
//   ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z 0x008B0B10, ?OnCreate@CCombatSequenceBase@@UAEXXZ 0x008B0650, the count block's deleter and operator delete 0x00BFE9BC.
// Port (agent BEH47, 2026-12-07, run uON4; landing beh46 ruling 1, nf303): onto the shared headers (the BEH46 uOC route) -- engine/CCombatSequence_BanditAttackSide.h (_VIRTUAL_MODEL)
//   over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb GetCreature / GetTarget references and PushAction),
//   engine/CCombatAction.h and engine/CCreatureAction_MidAttackSide.h.
//   Was: the row-local CCombatAction_008b8200 / CCombatSequenceBase_008b0650 / CCountedPointer models (made-up binders ?AddAction@CCombatSequenceBase_008b0650@@QAEXABUCCountedPointer@@@Z,
//   ?OnCreate@CCombatSequenceBase_008b0650@@UAEXXZ, ?Reset@CCountedPointer@@QAEXPAVCCombatActionBase@@@Z, the pointer-form action ctor binder).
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
#define FABLE_RETAIL_CCREATUREACTION_MIDATTACKSIDE_PROTOTYPE
#define FABLE_RETAIL_CCREATUREACTION_MIDATTACKSIDE_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_BANDITATTACKSIDE_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_MidAttackSide.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_BanditAttackSide.h"

void CCombatSequence_BanditAttackSide::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_MidAttackSide(GetCreature(), GetTarget()));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
