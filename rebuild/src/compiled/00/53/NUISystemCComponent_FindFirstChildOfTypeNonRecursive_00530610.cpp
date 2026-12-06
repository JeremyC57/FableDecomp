// NUISystem::CComponent::FindFirstChildOfTypeNonRecursive(EType) -- this component if its type matches, else the first direct child of that type, else null
// Leaf: ?FindFirstChildOfTypeNonRecursive@CComponent@NUISystem@@UAEPAV12@W4EType@2@@Z
// Retail 0x00530610. CComponent vftable slot 97 (Ego_r + FableWin). Calls GetType (slot 65, +0x104) on this and on each direct child of
// Children (+0xB0), oldest first.
// PRIORITY def20 (DEF19): was a row-local global-namespace model (QAE, `long` type); now the shared
//   engine/NUISystem_CComponent.h.
#include "engine/NUISystem_CComponent.h"
NUISystem::CComponent* NUISystem::CComponent::FindFirstChildOfTypeNonRecursive(NUISystem::EType type)
{
    if (GetType() == type)
        return this;
    for (unsigned long i = 0; i < Children.size(); ++i) {
        if (Children[i]->GetType() == type)
            return Children[i].Get();
    }
    return 0;
}
