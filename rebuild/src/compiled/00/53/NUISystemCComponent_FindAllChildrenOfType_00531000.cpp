// NUISystem::CComponent::FindAllChildrenOfType(EType, std::list<CComponent*>&) -- collect every component of the subtree of the type
//   (a match is not searched further)
// Leaf: ?FindAllChildrenOfType@CComponent@NUISystem@@UAEXW4EType@2@AAV?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@@Z
// Retail 0x00531000, 139 bytes, ret 8. CComponent vftable slot 6 (Ego_r + FableWin). Reads the Type byte (+0x12D, movzx); callees: malloc
// (the STLport list node), each child's FindAllChildrenOfType (slot 6, +0x18).
// PRIORITY def20 (DEF19): was a row-local model (`long`, `CRetailList<CComponent*>*`); now the shared engine/NUISystem_CComponent.h.
#include "engine/NUISystem_CComponent.h"
void NUISystem::CComponent::FindAllChildrenOfType(NUISystem::EType type, std::list<NUISystem::CComponent*>& found)
{
    if (Type == type) {
        found.push_back(this);
    } else {
        for (unsigned long i = 0; i < Children.size(); ++i)
            Children[i]->FindAllChildrenOfType(type, found);
    }
}
