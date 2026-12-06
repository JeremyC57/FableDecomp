// NUISystem::CComponent::FindAllChildren(CCharString, std::list<CComponent*>&) -- collect every component of the subtree with the name
//   (a match is not searched further)
// Leaf: ?FindAllChildren@CComponent@NUISystem@@UAEXVCCharString@@AAV?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@@Z
// Retail 0x00530F30, 198 bytes, ret 8. CComponent vftable slot 5 (Ego_r + FableWin). Callees: Compare 0x00411570 (the inline CCharString
// equality), malloc (the STLport list node), the CCharString copy ctor / dtor, each child's FindAllChildren (slot 5, +0x14).
// PRIORITY def20 (DEF19): was a row-local model (`CRetailList<CComponent*>&`, AAU); now the shared engine/NUISystem_CComponent.h.
//   FABLE_RETAIL_CCHARSTRING selects the retail CCharString (inline length-then-Compare ==).
#define FABLE_RETAIL_CCHARSTRING
#include "engine/NUISystem_CComponent.h"
void NUISystem::CComponent::FindAllChildren(CCharString name, std::list<NUISystem::CComponent*>& found)
{
    if (Name == name) {
        found.push_back(this);
    } else {
        for (unsigned long i = 0; i < Children.size(); ++i)
            Children[i]->FindAllChildren(name, found);
    }
}
