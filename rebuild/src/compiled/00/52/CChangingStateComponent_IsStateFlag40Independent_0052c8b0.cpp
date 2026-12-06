// NUISystem::CChangingStateComponent::IsZoomIndependent() const -- independent when the base says so or the target state carries flag 0x40
// Leaf: ?IsZoomIndependent@CChangingStateComponent@NUISystem@@UBE_NXZ
// Retail 0x0052C8B0, 56 bytes. CChangingStateComponent vftable slot 103 (Ego_r + FableWin). Calls the base CComponent::IsZoomIndependent
// 0x0052F1B0 directly (qualified call) and GetState(TargetState) (const overload, slot 134, +0x218); StateChangeFlag bit 0x40.
// PRIORITY def20 (DEF19): was a row-local model (`IsStateFlag40Independent`, QAE, global
//   namespace, calling the made-up `IsIndependentByDefault40` for 0x0052F1B0); now the shared engine/NUISystem_CChangingStateComponent.h.
#include "engine/NUISystem_CChangingStateComponent.h"
#include "engine/NUISystem_CUIState.h"
bool NUISystem::CChangingStateComponent::IsZoomIndependent() const
{
    bool independent = CComponent::IsZoomIndependent();
    const NUISystem::CUIState* state = GetState(TargetState);
    if (state != 0) {
        if (independent || (state->StateChangeFlag & 0x40))
            return true;
        return false;
    }
    return independent;
}
