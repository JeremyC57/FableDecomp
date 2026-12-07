// CAIStateGroupBase::AIAction_CombatPerformActionAndWait(const CCombatActionBase&, bool) -- post the combat action in a brain output
// (SetAsPerformAction: Types |= 8, a counted clone), suspend the brain microthread once, then keep suspending while the creature is
// still performing an action and the group is not stopping (optionally only while the current action still has this action's id);
// AI_ACTION_TERMINATE_PROCESS (1) when stopping, else AI_ACTION_FINISHED (2).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097DA40, 299 bytes (`ret 8`). Ego_r.pdb 0x00848800 + FableWin.pdb 0x028923F0
//          ?AIAction_CombatPerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCombatActionBase@@_N@Z (protected).
// Leaf: ?AIAction_CombatPerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCombatActionBase@@_N@Z
// Callees: CAIStateGroupBase::IsStopping 0x008FD010, CCreatureActionBase::GetActionID 0x00692620, CBrainOutput::CBrainOutput 0x00835620
//          (out of line), the action's virtual Clone (slot 11, +0x2c), CCountedPointer<CCreatureActionBase>::Reset 0x00668D90,
//          CAIBrain::SetOutput 0x0088B8F0, CSuspendableProcessMicrothread::SuspendSuspendableProcess (PBrain slot 2, +8),
//          CThingCreatureBase::IsPerformingAnyAction 0x006622A0, ~CBaseIntelligentPointer 0x00A01C10 and operator delete 0x00BFE9BC
//          (the implicit ~CBrainOutput, inlined on both returns).
// Shape: SetAsPerformAction is the inline body of engine/campfire_types.h (one PDB: FableWin.pdb 0x02833100 ?SetAsPerformAction@CBrainOutput@@QAEXABVCCreatureActionBase@@@Z);
//          the creature is GetCreature() (FableWin.pdb ?GetCreature@CAIStateGroupBase@@IBEAAVCThingAICreature@@XZ, inline through
//          CAIBrain::GetCreature; one PDB, FableWin 0x0288D7B0) and its current action PeekPCurrentAction() (one PDB: FableWin.pdb 0x01D27F70
//          ?PeekPCurrentAction@CThingCreatureBase@@QBEPBVCCreatureActionBase@@XZ, inline: `mov ecx,[creature+100h]`).
// Port (agent BEH39 uCP): the row-local CBrainOutput / CAIBrain / CCreatureActionBase / CThingCreatureBase / CAIStateGroupBase models and the
//          stand-in self ?AIAction_CombatPerformActionAndWait@CAIStateGroupBase@@QAEJPAVCCreatureActionBase@@_N@Z are replaced by the shared
//          headers and the PDB self (landing beh38 ruling 3: the self lands ahead of its made-up binders).
#include "fable_compiler.h"
#include <stddef.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_COMBATPERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_GETACTIONID
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/EAIAction.h"
#include "engine/campfire_types.h"

EAIActionReturn CAIStateGroupBase::AIAction_CombatPerformActionAndWait(const CCombatActionBase& action, bool wait)
{
    if (IsStopping())
        return AI_ACTION_TERMINATE_PROCESS;
    long id = action.GetActionID();
    CBrainOutput output;
    output.SetAsPerformAction(action);
    PBrain->SetOutput(output);
    PBrain->SuspendSuspendableProcess();
    while (GetCreature().IsPerformingAnyAction() && !IsStopping() &&
           (!wait || id == GetCreature().PeekPCurrentAction()->GetActionID()))
        PBrain->SuspendSuspendableProcess();
    if (IsStopping())
        return AI_ACTION_TERMINATE_PROCESS;
    return AI_ACTION_FINISHED;
}
