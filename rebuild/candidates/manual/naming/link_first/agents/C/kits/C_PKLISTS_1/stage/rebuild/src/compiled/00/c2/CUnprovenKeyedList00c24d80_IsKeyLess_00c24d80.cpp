// PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsKeyLess -- whether the key is below the pooled resource's index
// Leaf: ?IsKeyLess@?$PKCTRKeyedList@VCPooledResource@@K$1??_9@$BA@AE@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24D80, 24 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B3EC8 (CPooledResourceList) and 0x012B3BF8, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?IsKeyLess@?$PKCTRKeyedList@VCPooledResource@@K$1??_9@$BA@AE@@UBEHPBKPAVCPooledResource@@@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsKeyLess(const void* key, const void* item) const;
