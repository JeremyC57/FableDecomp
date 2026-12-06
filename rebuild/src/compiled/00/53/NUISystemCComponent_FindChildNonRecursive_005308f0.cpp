// NUISystem::CComponent::FindChildNonRecursive(CCharString name) -- this component when its name matches, else the last direct child whose name matches (no recursion)
// Leaf: ?FindChildNonRecursive@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z
// Retail 0x005308F0, ret 4. CComponent vftable slot 8 (Ego_r + FableWin). Compares each direct child's GetName (slot 84, +0x150; the
// returned string is destroyed after the compare), newest first; no recursion.
// PRIORITY def20 (DEF19): was a row-local global-namespace model (QAE); now the shared
//   engine/NUISystem_CComponent.h. FABLE_RETAIL_CCHARSTRING selects the retail CCharString (inline length-then-Compare ==).
//   FABLE_RETAIL_CBASICSTRING_COMPARE_BODY gives the Compare template body to the TU (called, not inlined),
//   so VC7.1 keeps the by-value name's block in a register across it, as retail; the child's name is its Name member (+0x20).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "engine/NUISystem_CComponent.h"
NUISystem::CComponent* NUISystem::CComponent::FindChildNonRecursive(CCharString name)
{
    if (Name == name)
        return this;
    for (long i = (long)Children.size() - 1; i != -1; --i) {
        if (Children[i]->Name == name)
            return Children[i].Get();
    }
    return 0;
}
