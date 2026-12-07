// CCombatSequence_WillForcePushLongRange::OnCreate() -- queue the force-push "into" combat animation and a level-1 CCreatureAction_CastWillForceSpell with its release animation, then the base OnCreate
// Retail: Fable.exe (TLC, VC7.1) @ 0x00909520, 276 bytes, thiscall, plain `ret`.
// Leaf: ?OnCreate@CCombatSequence_WillForcePushLongRange@@UAEXXZ
// Identity (proven): slot 1 (OnCreate) of CCombatSequence_WillForcePushLongRange vftable 0x0127A30C; Ego_r.pdb + FableWin.pdb ?OnCreate@CCombatSequence_WillForcePushLongRange@@UAEXXZ (the row's landed Leaf).
// Callees: operator new 0x00BFEA1A; CCreatureAction_PlayCombatAnimation ctor 0x008B7F80 (Ego_r + FableWin, landed in the reference form); CCreatureAction_CastWillForceSpell ctor 0x008BB200 (Ego_r 0x008F3720 + FableWin 0x02A164E0, landed in the reference form; the header _CLASS declaration); CCountedPointer<CCombatActionBase>::Reset 0x00905FD0,
//   ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z 0x008B0B10, ?OnCreate@CCombatSequenceBase@@UAEXXZ 0x008B0650, the count block's deleter and operator delete 0x00BFE9BC.
// Port (agent BEH47, 2026-12-07, run uON3; landing beh46 ruling 1, nf303): onto the shared headers (the BEH46 uOC route) -- engine/CCombatSequence_WillForcePushLongRange.h (the existing FABLE_RETAIL_CCOMBATSEQUENCE_WILLFORCEPUSHLONGRANGE class + the new declaration-only _ONCREATE)
//   over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb GetCreature / GetTarget references and PushAction),
//   engine/CCombatAction.h and engine/CCreatureAction_PlayCombatAnimation.h, engine/CCreatureAction_CastWillForceSpell.h.
//   Was: the row-local CCombatSequenceBase / CCountedPointer / action models (made-up binder ?AddAction@CCombatSequenceBase@@QAEXABUCCountedPointer@@@Z for PushAction,
//   and the other row-local stand-ins wsweep lists in the run README).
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
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_JACK_STAGE2_UPDATE
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLFORCESPELL_CLASS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLFORCEPUSHLONGRANGE
#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLFORCEPUSHLONGRANGE_ONCREATE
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
#include "engine/CCreatureAction_PlayCombatAnimation.h"
#include "engine/CCreatureAction_CastWillForceSpell.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequenceBase.h"
#include "engine/CCombatSequence_WillForcePushLongRange.h"

void CCombatSequence_WillForcePushLongRange::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_PlayCombatAnimation(GetCreature(), GetTarget(), "ST_FORCE_PUSH_INTO", true));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_CastWillForceSpell(GetCreature(), 1, true, "ST_FORCE_PUSH_RELEASE"));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
