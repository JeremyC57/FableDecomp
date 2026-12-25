// PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::IsLess -- whether the handle of the first resource entry is below that of the second
// Leaf: ?IsLess@?$PKCTRKeyedList@UCResourceWorld@@K$1?GetHandle@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B480, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B42B0 (CResourceKeyIndex) and 0x012B43D0, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsLess_00c2b480@@YGHPAUT@@0@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::IsLess(const void* a, const void* b) const;
