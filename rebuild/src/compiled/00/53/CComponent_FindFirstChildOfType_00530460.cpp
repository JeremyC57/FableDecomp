// NUISystem::CComponent::FindFirstChildOfType(EType) -- this component if its type matches, else the first match in the children (depth first)
// Leaf: ?FindFirstChildOfType@CComponent@NUISystem@@UAEPAV12@W4EType@2@@Z
// Retail 0x00530460. CComponent vftable slot 9 (Ego_r + FableWin). Calls GetType (slot 65, +0x104) and the children's FindFirstChildOfType
// (slot 9, +0x24) over Children (+0xB0), oldest first.
// PRIORITY def20 (DEF19): was a row-local global-namespace model (`CComponent_Retail::FindFirstChildOfType(long)`); now the shared
//   engine/NUISystem_CComponent.h.
#include "engine/NUISystem_CComponent.h"
NUISystem::CComponent* NUISystem::CComponent::FindFirstChildOfType(NUISystem::EType type)
{
    if (GetType() == type)
        return this;
    for (unsigned long i = 0; i < Children.size(); ++i) {
        NUISystem::CComponent* found = Children[i]->FindFirstChildOfType(type);
        if (found)
            return found;
    }
    return 0;
}
