// CCombatActionBase::InitialiseActionTimes() -- sets the action's total time (frames) from its animation's duration and the action time from the animation's PERFORM_ACTION event, both moved by the animation's delay
// Leaf: ?InitialiseActionTimes@CCombatActionBase@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00856A20, 154 bytes.
// Callees: NAnimationEvents::GetGameEventManager 0x006F90B0, CManager::AnimHasEvent 0x006F9720 and GetEventTimeInSeconds 0x006F9790, CBaseIntelligentPointer::GetPItem 0x00A01B50, CThingCreatureBase::GetAnimDuration 0x006627F0
//   (seconds), __ftol2 0x00BFEA70, the virtual GetAnimDelayTime (slot 6, twice).
// Data: CMainGameComponent::ConstantFPS 0x01375550, PERFORM_ACTION 0x013BACD0 (its initializer in both PDBs).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMDURATION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CCombatActionBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/NAnimationEvents_CManager.h"

extern const CCharString PERFORM_ACTION;    // 0x013BACD0

void CCombatActionBase::InitialiseActionTimes()
{
    long frames_per_second = CMainGameComponent::GetConstantFPS();
    TotalTime = 0;
    long anim_index = PAnimEntry->BankIndex;
    const NAnimationEvents::CManager& manager = NAnimationEvents::GetGameEventManager();
    if (manager.AnimHasEvent(anim_index, PERFORM_ACTION)) {
        ActionTime = (long)(manager.GetEventTimeInSeconds(anim_index, PERFORM_ACTION) * frames_per_second) + TotalTime;
        HasPerformAction = true;
    }
    TotalTime = (long)(PCreature->GetAnimDuration(anim_index) * frames_per_second + TotalTime);
    if (ActionTime >= 0)
        ActionTime += GetAnimDelayTime();
    TotalTime += GetAnimDelayTime();
}
