// CCombatSequence_TrollRockAdvance::OnCreate() -- queue a CCreatureAction_WalkInto, a CCreatureAction_TrollPursue and a CCreatureAction_WalkOutOf for the
//   sequence's creature and target (one CCombatAction local reused), then the base OnCreate
// Retail: Fable.exe (TLC, VC7.1) @ 0x00907D00, 256 bytes (incl. int3 padding), thiscall, plain `ret`.
// Leaf: ?OnCreate@CCombatSequence_TrollRockAdvance@@UAEXXZ
// Identity (proven): slot 1 (OnCreate) of CCombatSequence_TrollRockAdvance vftable 0x0127999C; Ego_r.pdb 0x0092E710 + FableWin.pdb 0x02B424F0
//   ?OnCreate@CCombatSequence_TrollRockAdvance@@UAEXXZ (the row's landed Leaf, unchanged).
// Callees: operator new 0x00BFEA1A; the action ctors in their FableWin reference forms (one PDB each; ported in this run): WalkInto 0x00908400
//   ??0CCreatureAction_WalkInto@@QAE@AAVCThingCreatureBase@@0@Z, TrollPursue 0x00908340 ??0CCreatureAction_TrollPursue@@QAE@AAVCThingCreatureBase@@0@Z,
//   WalkOutOf 0x009083A0 ??0CCreatureAction_WalkOutOf@@QAE@AAVCThingCreatureBase@@0@Z; CCountedPointer<CCombatActionBase>::Reset 0x00905FD0,
//   ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z 0x008B0B10, ?OnCreate@CCombatSequenceBase@@UAEXXZ 0x008B0650, the count block's deleter and
//   operator delete 0x00BFE9BC.
// Port (agent BEH48, 2026-12-07, run uAC3): onto the shared headers, the uON4 0x00907BE0 TrollRockPursue form -- engine/CCombatSequence_TrollRockAdvance.h
//   (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb GetCreature / GetTarget
//   references and PushAction), engine/CCombatAction.h and the three action headers (_VIRTUAL_MODEL + _CTOR; WalkOutOf's header is new, hand-written).
//   Was: row-local SCountBlock / CCountedPointer / CCombatSequenceBase / action models emitting the pointer-form ctor binders
//   ??0CCreatureAction_{WalkInto,TrollPursue,WalkOutOf}@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z and ?Reset@CCountedPointer@@QAEXPAVCCombatActionBase@@@Z.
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
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCREATUREACTION_WALKINTO_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_WALKINTO_CTOR
#define FABLE_RETAIL_CCREATUREACTION_TROLLPURSUE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TROLLPURSUE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_WALKOUTOF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_WALKOUTOF_CTOR
#define FABLE_RETAIL_CCOMBATSEQUENCE_TROLLROCKADVANCE_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_WalkInto.h"
#include "engine/CCreatureAction_TrollPursue.h"
#include "engine/CCreatureAction_WalkOutOf.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_TrollRockAdvance.h"

void CCombatSequence_TrollRockAdvance::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_WalkInto(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_TrollPursue(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_WalkOutOf(GetCreature(), GetTarget()));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
