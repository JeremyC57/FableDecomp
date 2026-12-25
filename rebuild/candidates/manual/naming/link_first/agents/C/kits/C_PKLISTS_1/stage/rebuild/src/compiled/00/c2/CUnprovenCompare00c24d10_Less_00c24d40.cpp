// PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsLess -- whether the index of the first pooled resource is below that of the second
// Leaf: ?IsLess@?$PKCTRKeyedList@VCPooledResource@@K$1??_9@$BA@AE@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24D40, 31 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B3EC8 (CPooledResourceList) and 0x012B3BF8, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?IsLess@?$PKCTRKeyedList@VCPooledResource@@K$1??_9@$BA@AE@@UBEHPAVCPooledResource@@0@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    V x = (static_cast<const T*>(a)->*Getter)();      // the getter is virtual: both keys are copied before the comparison
    V y = (static_cast<const T*>(b)->*Getter)();
    return x < y;
}

template int PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsLess(const void* a, const void* b) const;
