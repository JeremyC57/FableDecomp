// NUISystem::CComponent::FindChildForward(CCharString name) -- this component when its name matches, else the first non-null FindChildForward answer of the children, searched from the first child on
// Leaf: ?FindChildForward@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z
// Retail 0x00530830, ret 4. As FindChild 0x00530780 but oldest child first, through FindChildForward (slot 4, +0x10). CComponent vftable
// slot 4 (Ego_r + FableWin).
// PRIORITY def20 (DEF19): was a row-local global-namespace model; now the shared
//   engine/NUISystem_CComponent.h. FABLE_RETAIL_CCHARSTRING selects the retail CCharString (inline length-then-Compare ==).
#define FABLE_RETAIL_CCHARSTRING
#include "engine/NUISystem_CComponent.h"
NUISystem::CComponent* NUISystem::CComponent::FindChildForward(CCharString name)
{
    if (Name == name)
        return this;
    for (unsigned long i = 0; i < Children.size(); ++i) {
        NUISystem::CComponent* found = Children[i]->FindChildForward(name);
        if (found)
            return found;
    }
    return 0;
}
