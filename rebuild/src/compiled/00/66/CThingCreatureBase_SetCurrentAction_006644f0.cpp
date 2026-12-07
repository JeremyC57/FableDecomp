// CThingCreatureBase::SetCurrentAction(const CCreatureActionBase& action) -- make `action` (its preceding action when it has one, else a clone) the creature's current action when the creature is free to perform it: the new action takes the old action's animation entry as its preceding one and is initialised; if it is still current afterwards, update it now during a frame update and finish the unfinished old action. A refused queuable action is offered to the combat component as the possible queued action
// Leaf: ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006644F0, length 384 bytes (`ret 4`). Ego_r.pdb 0x005428E0-area / FableWin.pdb
//   ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z; the CCountedPointer overload follows at 0x00664670.
// Port (agent BEH35, 2026-12-07; pays the uUA in-place debt, T3 nf310): the row-local CThing / CThingCreatureBase / CCreatureActionBase /
//   CTCCombat / CVectorMap models replaced by the shared headers. The action's virtual slots are the retail CCreatureActionBase ones
//   (engine/CCreatureActionBase.h retail branch, CBaseObject's two slots first): +0x10 FinishAction, +0x2C Clone, +0x30 Initialise,
//   +0x68 IsQueuable (were the made-up OnReplaced / Clone / Start / IsCombatAction). The take-over call 0x00669280 is
//   ?SetPPreceedingAnimationEntry@CCreatureActionBase@@QAEXAAV?$CCountedPointer@VCAnimationEntry@@@@@Z (Ego_r + FableWin; was the
//   made-up TakeOver(const CActionState&)) on the old action's PAnimEntry +0x74 through FableWin's inline non-const GetPAnimationEntry;
//   the finished test is FableWin's inline IsFinished (+0x61); the queued-action offer binds Ego_r / FableWin
//   ?SetPossibleQueuedAction@CTCCombat@@QAE_NABVCCreatureActionBase@@@Z (was the made-up pointer form); the component lookup is
//   CThing::GetTC<CTCCombat>(TCI_COMBAT) (the UsingComponents bit 16 of +0x24, CVectorMap::LowerBound 0x0040F020).
// Layout (retail): CThingCreatureBase::PCurrentAction +0x100, CurrentlyFrameUpdating bit 0 of +0x15C; CCreatureActionBase Finished +0x61,
//   PAnimEntry +0x74 (engine/CCreatureActionBase.h FULL_MEMBERS, sizeof 0xA8).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEACTION
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_SETPOSSIBLEQUEUEDACTION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETCURRENTACTION
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"                    // Reset(T*) out of line (0x00668D90)
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"

bool CThingCreatureBase::SetCurrentAction(const CCreatureActionBase& action)
{
    if (IsFreeToPerformAction(action)) {
        CCountedPointer<CCreatureActionBase> old_action = PCurrentAction;
        if (action.HasPrecedingAction()) {
            CCreatureActionBase* preceding_action = 0;
            action.GetPrecedingAction(preceding_action);
            PCurrentAction.Reset(preceding_action);
        } else {
            PCurrentAction.Reset(action.Clone());
        }
        CCountedPointer<CCreatureActionBase> new_action = PCurrentAction;
        if (old_action.Get())
            new_action->SetPPreceedingAnimationEntry(old_action->GetPAnimationEntry());
        new_action->Initialise();
        if (new_action.Get() != PCurrentAction.Get())
            return false;
        if (CurrentlyFrameUpdating)
            UpdateAction();
        if (old_action.Get() && !old_action->IsFinished())
            old_action->FinishAction();
        return true;
    }
    CTCCombat* combat;
    if (action.IsQueuable() && GetTC(TCI_COMBAT, &combat))
        combat->SetPossibleQueuedAction(action);
    return false;
}
