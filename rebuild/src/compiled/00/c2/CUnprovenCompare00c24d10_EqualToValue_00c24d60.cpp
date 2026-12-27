// PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsKeyEqual -- whether the pooled resource has the index given as the key
// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@VCPooledResource@@K$1??_9@$BA@AE@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24D60, 27 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B3EC8 (CPooledResourceList) and 0x012B3BF8, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?IsKeyEqual@?$PKCTRKeyedList@VCPooledResource@@K$1??_9@$BA@AE@@UBEHABKPAVCPooledResource@@@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsKeyEqual(const void* key, const void* item) const;
