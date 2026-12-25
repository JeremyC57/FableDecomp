// PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::IsKeyLess -- whether the key is below the resource entry's handle
// Leaf: ?IsKeyLess@?$PKCTRKeyedList@UCResourceWorld@@K$1?GetHandle@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B4C0, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B42B0 (CResourceKeyIndex) and 0x012B43D0, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsKeyLess_00c2b4c0@@YGHPAUA@@PAUB@@@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::IsKeyLess(const void* key, const void* item) const;
