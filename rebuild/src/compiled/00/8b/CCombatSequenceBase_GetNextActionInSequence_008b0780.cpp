// CCombatSequenceBase::GetNextActionInSequence() -- the action at CurrentActionIndex (re-initialised), unless an incapacitated target cancels an interruptable melee sequence
// Leaf: ?GetNextActionInSequence@CCombatSequenceBase@@QAEPAVCCombatActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B0780, length 94 bytes (+ int3 padding).
// Callees: IsIncapacitated @ 0x0085F0C0 (`__fastcall`, the thing in ecx), IsMeleeSequence (vslot 7,
// `call [eax+1Ch]`), IsInterruptable (vslot 5, `call [edx+14h]`), CCreatureActionBase::ReinitialiseActionID
// @ 0x00692450 on the selected action.
// The target test is one `&&` chain (non-null, not dead = bit 0 of the flag byte at +0x91, incapacitated,
// melee, interruptable) that returns null; otherwise the index is range checked as in
// IsNextActionInSequenceStrikeAction and the counted pointee is returned after its id is refreshed.
// Agent BEH44 (2026-12-07, run uSB; the CCombatSequence OnCreate pass): port + respell onto the shared headers. Was the made-up
//   ?GetNextActionInSequence@CCombatSequenceBase_Retail@@QAEPAVCCombatActionBase@@XZ over row-local models; now Ego_r.pdb + FableWin.pdb
//   ?GetNextActionInSequence@CCombatSequenceBase@@QAEPAVCCombatActionBase@@XZ (the existing binder line, witness 0x006EB600) on engine/CCombatSequenceBase.h
//   (_NEXTACTION), engine/CCombatAction.h, engine/NCreatureMode.h (IsIncapacitated, FableWin.pdb ?IsIncapacitated@NCreatureMode@@YI_NABVCThing@@@Z) and
//   engine/CCreatureActionBase.h (_REINITIALISEACTIONID: the call binds Ego_r + FableWin ?ReinitialiseActionID@CCreatureActionBase@@QAEXXZ, the self
//   0x00692450 respelt in this run, replacing the made-up ?ReinitialiseActionID@CCombatActionBase@@QAEXXZ line).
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
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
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
#include "engine/NCreatureMode.h"
CCombatActionBase* CCombatSequenceBase::GetNextActionInSequence()
{
    CThingCreatureBase* target = &Target;
    if (target && !target->IsDead() && NCreatureMode::IsIncapacitated(*target) && IsMeleeSequence() && IsInterruptable())
        return 0;
    long index = CurrentActionIndex;
    if (index >= 0 && (unsigned long)index < CombatActions.size()) {
        CCombatActionBase* action = CombatActions[index].CreatureAction.Get();
        if (action)
            action->ReinitialiseActionID();
        return action;
    }
    return 0;
}
