// PKCTRKeyedList<CDriverGroup, unsigned long, &CDriverGroup::GetNumber>::IsKeyEqual -- whether the driver group has the number given as the key
// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@UCDriverGroup@@K$1?GetNumber@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0FAA0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B23F0 (CDriverGroupList) and 0x012B2518, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?PKCTRList_IsKeyEqual_00c0faa0@@YG_NPAUA@@PAUB@@@Z.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CDriverGroup, unsigned long, &CDriverGroup::GetNumber>::IsKeyEqual(const void* key, const void* item) const;
