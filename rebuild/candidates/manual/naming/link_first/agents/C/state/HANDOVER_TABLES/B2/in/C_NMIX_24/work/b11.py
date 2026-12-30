from pre2 import CB
from b3 import *
wr('00856a20','''// CCombatActionBase::InitialiseActionTimes() -- sets the action's total time (frames) from its animation's duration and the action time from the animation's PERFORM_ACTION event, both moved by the animation's delay
// Leaf: ?InitialiseActionTimes@CCombatActionBase@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00856A20, 154 bytes.
// Callees: NAnimationEvents::GetGameEventManager 0x006F90B0, CManager::AnimHasEvent 0x006F9720 and GetEventTimeInSeconds 0x006F9790, CBaseIntelligentPointer::GetPItem 0x00A01B50, CThingCreatureBase::GetAnimDuration 0x006627F0
//   (seconds), __ftol2 0x00BFEA70, the virtual GetAnimDelayTime (slot 6, twice).
// Data: CMainGameComponent::ConstantFPS 0x01375550, PERFORM_ACTION 0x013BACD0 (its initializer in both PDBs).
'''+CB%('#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY\n#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMDURATION\n','')+'''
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
}''')
