// CCombatSequenceBase::IsNextActionInSequenceStrikeAction() const -- does the action at CurrentActionIndex take part in a combo chain (vslot 16)
// Leaf: ?IsNextActionInSequenceStrikeAction@CCombatSequenceBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B0750, length 41 bytes (+ int3 padding).
// Callees: CCombatActionBase vslot 16 (`call [edx+40h]`) on the counted pointee.
// A negative or out-of-range index (unsigned compare against `(last - first) >> 3`) is false; the
// three conditions are one `&&` chain behind `if (..) return true; return false;` (a `return a && b` would
// widen the result to eax).
// Agent BEH44 (2026-12-07, run uSB; the CCombatSequence OnCreate pass, landing beh42 ruling 7): port + respell onto the shared headers. Was the
//   made-up ?IsNextActionInSequenceStrikeAction@CCombatSequenceBase_Retail@@QAE_NXZ over row-local CCombatSequenceBase_Retail / CCombatAction /
//   CRetailVector models (no Leaf line); now Ego_r.pdb + FableWin.pdb ?IsNextActionInSequenceStrikeAction@CCombatSequenceBase@@QBE_NXZ (the existing
//   binder line, witness 0x006ED030) on engine/CCombatSequenceBase.h (new add-only FABLE_RETAIL_CCOMBATSEQUENCEBASE_NEXTACTION), engine/CCombatAction.h
//   and the std::vector<CCombatAction> member. The vslot-16 call (`call [edx+40h]`) is CCreatureActionBase::IsPartOfComboChain in the header's slot order
//   (CCombatActionBase vftable 0x01259E44 slot 16; overridden at slot 16 by CCreatureAction_InterruptableMidAttack 0x006F58B0).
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
#define FABLE_RETAIL_CCREATUREACTIONBASE_REINITIALISEACTIONID
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_NEXTACTION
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
#include "engine/CCombatAction.h"
#include "engine/CCombatSequenceBase.h"

bool CCombatSequenceBase::IsNextActionInSequenceStrikeAction() const
{
    long index = CurrentActionIndex;
    if (index >= 0 && (unsigned long)index < CombatActions.size() && CombatActions[index].CreatureAction->IsPartOfComboChain())
        return true;
    return false;
}
