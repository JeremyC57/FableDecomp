// PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::IsKeyEqual -- whether the resource entry has the owner given as the key
// Leaf: ?IsKeyEqual@?$PKCTRMultiKeyedList@UCResourceWorld@@PAX$1?GetOwner@1@QBEABQAXXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B600, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B42F8 (CResourceOwnerIndex) and 0x012B4418, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsKeyEqual_00c2b600@@YG_NPAUA@@PAUB@@@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::IsKeyEqual(const void* key, const void* item) const;
