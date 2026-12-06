// NUISystem::CComponent::HasChild(CComponent*) -- true for the component itself or when any child (searched newest first) has it in its subtree
// Leaf: ?HasChild@CComponent@NUISystem@@UBE_NPAV12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005309E0, length 81 bytes (+ int3 padding).
// Callees: vtable slot 10 (+0x28) = HasChild on each child component (the recursion through the
// child's own override). Slot 10 of every NUISystem component vtable (0x0122F5FC .. 0x0124C254 in
// rtti-vtables.tsv) is this body. Children is the std::vector<CCountedPointer<CComponent>> at
// +0xb0 in retail (Ego_r.pdb +0xb8: the States map before it is 4 bytes smaller in the shipped
// binary and the retail vector itself is 12 bytes), 8-byte elements {object, count block}, hence
// the `_Retail` model. The scan runs from the last child down to index -1; the element is reached
// through the retail-vector iterator object (`*(begin() + i)`), which is why `first` is reloaded
// from the member on every pass instead of being kept in a register across the virtual call.
// PRIORITY def20 (DEF19): was a row-local global-namespace model; now the shared engine/NUISystem_CComponent.h (virtual, const, slot 10; Ego_r + FableWin).
#include "engine/NUISystem_CComponent.h"
bool NUISystem::CComponent::HasChild(NUISystem::CComponent* child) const
{
    if (this == child)
        return true;
    for (long i = Children.size() - 1; i != -1; --i) {
        bool found = Children[i]->HasChild(child);
        if (found)
            return found;                                       // the child's own answer is returned as is (al from the call)
    }
    return false;
}
