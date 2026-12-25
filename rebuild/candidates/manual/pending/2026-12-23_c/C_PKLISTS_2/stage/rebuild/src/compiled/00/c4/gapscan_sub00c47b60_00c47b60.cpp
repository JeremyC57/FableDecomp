// PKCTRUnkeyedList<CAmbientChannel>::IsEqual -- whether the two are one object
// Leaf: ?IsEqual@?$PKCTRUnkeyedList@VCAmbientChannel@@@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47B60, 18 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B7FD0 (CAmbientChannelList) and 0x012B7F40, the list class below it. Classes: libpk/CAmbientTriggerLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsEqual_00c47b60@@YG_NPAX0@Z.
#include "libpk/CAmbientTriggerLists.h"

template <class T>
int PKCTRUnkeyedList<T>::IsEqual(const void* a, const void* b) const
{
    return a == b;
}

template int PKCTRUnkeyedList<CAmbientChannel>::IsEqual(const void* a, const void* b) const;
