// CCombatSequenceWhisperStrikeStrafeBack::OnCreate() -- queue a CCreatureAction_InterruptableNearAttack (its inline ctor expanded) and a
//   CCreatureAction_StrafeBackward for the sequence's creature and target (one CCombatAction local reused), then the base OnCreate
// Retail: Fable.exe (TLC, VC7.1) @ 0x00909FD0, 210 bytes (224 with padding), thiscall, plain `ret`.
// Leaf: ?OnCreate@CCombatSequenceWhisperStrikeStrafeBack@@UAEXXZ
// Identity (proven): slot 1 (OnCreate) of the CCombatSequenceWhisperStrikeStrafeBack vftable; Ego_r.pdb + FableWin.pdb
//   ?OnCreate@CCombatSequenceWhisperStrikeStrafeBack@@UAEXXZ (the landed self, unchanged; the HEAD Leaf line was the bare prefix `OnCreate`).
// Callees: operator new 0x00BFEA1A; ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z 0x00857F30 under the inline
//   CCreatureAction_InterruptableNearAttack ctor (FableWin, one PDB; vtable 0x01262D94); ??0CCreatureAction_StrafeBackward@@QAE@AAVCThingCreatureBase@@0@Z
//   0x008BFD60 (Ego_r + FableWin; bound); CCountedPointer<CCombatActionBase>::Reset 0x00905FD0, ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z
//   0x008B0B10, ?OnCreate@CCombatSequenceBase@@UAEXXZ 0x008B0650, the count block's deleter and operator delete 0x00BFE9BC.
// Port (agent BEH48, 2026-12-07, run uNA1; landing beh46 ruling 2, landing beh47 open list): onto the shared headers, the uOC2 0x00908C80 form --
//   engine/CCombatSequenceWhisperStrikeStrafeBack.h (_VIRTUAL_MODEL) over CCombatSequenceBase.h (_ACCESSORS), CCombatAction.h,
//   CCreatureAction_InterruptableNearAttack.h (_VIRTUAL_MODEL + _INLINE_CTOR) and CCreatureAction_StrafeBackward.h (_VIRTUAL_MODEL + _CTOR).
//   Was: row-local SCountBlock / CCountedPointer / CCombatSequenceBase / InterruptableNearAttack models and the made-up second action class
//   CCombatAction_GenericResponseToDrain (binder ??0CCombatAction_GenericResponseToDrain@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z at 0x008BFD60, in no PDB set).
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
#define FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_CTOR
#define FABLE_RETAIL_CCOMBATSEQUENCEWHISPERSTRIKESTRAFEBACK_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_StrafeBackward.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequenceWhisperStrikeStrafeBack.h"

void CCombatSequenceWhisperStrikeStrafeBack::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_InterruptableNearAttack(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_StrafeBackward(GetCreature(), GetTarget()));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
