// PKCTRUnkeyedList<CAmbientChannel>::IsLess -- the order of the items is that of their addresses
// Leaf: ?IsLess@?$PKCTRUnkeyedList@VCAmbientChannel@@@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47B80, 15 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B7FD0 (CAmbientChannelList) and 0x012B7F40, the list class below it. Classes: libpk/CAmbientTriggerLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsLess_00c47b80@@YGHII@Z.
#include "libpk/CAmbientTriggerLists.h"

template <class T>
int PKCTRUnkeyedList<T>::IsLess(const void* a, const void* b) const
{
    return a < b;
}

template int PKCTRUnkeyedList<CAmbientChannel>::IsLess(const void* a, const void* b) const;
