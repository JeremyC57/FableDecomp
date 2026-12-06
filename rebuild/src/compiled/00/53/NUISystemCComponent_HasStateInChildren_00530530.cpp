// NUISystem::CComponent::HasStateInChildren(unsigned long) -- true when any child reports the state through HasState or its own children
// Leaf: ?HasStateInChildren@CComponent@NUISystem@@UAE_NK@Z
// Retail 0x00530530. CComponent vftable slot 45 (Ego_r + FableWin). Calls HasState (slot 44, +0xB0) and HasStateInChildren (slot 45,
// +0xB4) on each child of Children (+0xB0).
// PRIORITY def20 (DEF19): was a row-local model (global-namespace CComponent over a retail vector view);
//   now the shared engine/NUISystem_CComponent.h.
#include "engine/NUISystem_CComponent.h"
bool NUISystem::CComponent::HasStateInChildren(unsigned long state)
{
    for (unsigned long i = 0; i < Children.size(); ++i) {
        if (Children[i]->HasState(state))
            return true;
        if (Children[i]->HasStateInChildren(state))
            return true;
    }
    return false;
}
