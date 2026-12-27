// PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsEqual -- whether two of the pooled resources have the same index
// Leaf: ?IsEqual@?$PKCTRKeyedList@VCPooledResource@@K$1??_9@$BA@AE@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24D10, 36 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B3EC8 (CPooledResourceList) and 0x012B3BF8, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?IsEqual@?$PKCTRKeyedList@VCPooledResource@@K$1??_9@$BA@AE@@UBEHPAVCPooledResource@@0@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    V x = (static_cast<const T*>(a)->*Getter)();      // the getter is virtual: both keys are copied before the comparison
    V y = (static_cast<const T*>(b)->*Getter)();
    return x == y;
}

template int PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsEqual(const void* a, const void* b) const;
