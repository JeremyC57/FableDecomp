// NUISystem::CComponent::FindChild(CCharString name) -- this component when its name matches, else the first non-null FindChild answer of the children, searched from the last child back
// Leaf: ?FindChild@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z
// Retail 0x00530780, 168 bytes, ret 4 (the string is by value, destroyed here). Callees: CCharString equality inlined around Compare
// 0x00411570, the CCharString copy ctor 0x0099EC30 (the child's by-value argument), ~CCharString 0x0099EAE0, the child's FindChild (slot 3,
// +0x0C). CComponent vftable slot 3 (Ego_r + FableWin). Children are searched from the last back to the first.
// PRIORITY def20 (DEF19): was a row-local global-namespace model; now the shared
//   engine/NUISystem_CComponent.h. FABLE_RETAIL_CCHARSTRING selects the retail CCharString (inline length-then-Compare ==).
#define FABLE_RETAIL_CCHARSTRING
#include "engine/NUISystem_CComponent.h"
NUISystem::CComponent* NUISystem::CComponent::FindChild(CCharString name)
{
    if (Name == name)
        return this;
    for (long i = (long)Children.size() - 1; i != -1; --i) {
        NUISystem::CComponent* found = Children[i]->FindChild(name);
        if (found)
            return found;
    }
    return 0;
}
