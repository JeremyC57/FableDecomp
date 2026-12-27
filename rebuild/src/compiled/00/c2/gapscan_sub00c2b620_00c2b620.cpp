// PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::IsKeyLess -- whether the key is below the resource entry's owner
// Leaf: ?IsKeyLess@?$PKCTRMultiKeyedList@UCResourceWorld@@PAX$1?GetOwner@1@QBEABQAXXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B620, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B42F8 (CResourceOwnerIndex) and 0x012B4418, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsKeyLess_00c2b620@@YGHPAUA@@PAUB@@@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::IsKeyLess(const void* key, const void* item) const;
