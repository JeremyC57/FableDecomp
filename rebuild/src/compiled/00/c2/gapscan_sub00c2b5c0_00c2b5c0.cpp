// PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::IsEqual -- whether the two are one object
// Leaf: ?IsEqual@?$PKCTRMultiKeyedList@UCResourceWorld@@PAX$1?GetOwner@1@QBEABQAXXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B5C0, 18 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B42F8 (CResourceOwnerIndex) and 0x012B4418, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsEqual_00c2b5c0@@YG_NPAX0@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    return a == b;
}

template int PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::IsEqual(const void* a, const void* b) const;
