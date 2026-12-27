// PKCTRUnkeyedList<CSoundResource>::IsLess -- the order of the items is that of their addresses
// Leaf: ?IsLess@?$PKCTRUnkeyedList@UCSoundResource@@@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C454D0, 15 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B7CE8 (CAmbientSoundList) and 0x012B7C58, the list class below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsLess_00c454d0@@YGHII@Z.
#include "libpk/CResourceLists.h"

template <class T>
int PKCTRUnkeyedList<T>::IsLess(const void* a, const void* b) const
{
    return a < b;
}

template int PKCTRUnkeyedList<CSoundResource>::IsLess(const void* a, const void* b) const;
