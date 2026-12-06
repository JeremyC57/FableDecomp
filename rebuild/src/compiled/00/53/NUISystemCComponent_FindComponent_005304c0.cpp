// NUISystem::CComponent::FindComponent(CComponent*) -- this component when it is the one asked for, else the first non-null answer of the
//   children (oldest first)
// Leaf: ?FindComponent@CComponent@NUISystem@@UAEPAV12@PAV12@@Z
// Retail 0x005304C0. CComponent vftable slot 85 (Ego_r + FableWin). Recurses through slot 85 on each child of Children (+0xB0, STLport
// vector<CCountedPointer<CComponent> >).
// PRIORITY def20 (DEF19): was a row-local model (global-namespace CComponent over a retail vector view);
//   now the shared engine/NUISystem_CComponent.h.
#include "engine/NUISystem_CComponent.h"
NUISystem::CComponent* NUISystem::CComponent::FindComponent(NUISystem::CComponent* component)
{
    if (component == this)
        return this;
    for (unsigned long i = 0; i < Children.size(); ++i) {
        NUISystem::CComponent* found = Children[i]->FindComponent(component);
        if (found)
            return found;
    }
    return 0;
}
