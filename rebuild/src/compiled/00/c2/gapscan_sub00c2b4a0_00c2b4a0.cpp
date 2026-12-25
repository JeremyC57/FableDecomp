// PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::IsKeyEqual -- whether the resource entry has the handle given as the key
// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@UCResourceWorld@@K$1?GetHandle@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B4A0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B42B0 (CResourceKeyIndex) and 0x012B43D0, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsKeyEqual_00c2b4a0@@YG_NPAUA@@PAUB@@@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::IsKeyEqual(const void* key, const void* item) const;
