// Leaf: ?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CRENDERSTATEMANAGER
#include "engine/CRenderStateManager.h"

// Ego_r 00B70300. State type 4 terminates a capture. A state already on
// the update list still gets its desired value and mask restored.
void CRenderStateManager::RestoreCaptureBlock()
{
    --StateStackSize;
    CStateInfo* state = StateStack[StateStackSize].State;
    while (state->StateType != 4) {
        state->BookmarkMask -= CurrentBookmarkMask;
        state->DesiredState = StateStack[StateStackSize].Value;
        if (!state->DirtyListFlag) {
            state->DirtyListFlag = true;
            StateUpdateList[StateUpdateListSize] = state;
            ++StateUpdateListSize;
        }
        --StateStackSize;
        state = StateStack[StateStackSize].State;
    }
    CurrentBookmarkMask >>= 1;
}
