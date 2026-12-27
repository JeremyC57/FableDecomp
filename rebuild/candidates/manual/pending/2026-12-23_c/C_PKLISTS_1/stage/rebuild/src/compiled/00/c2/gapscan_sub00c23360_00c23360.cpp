// PKCTRUnkeyedList<CStreamBuffer>::IsLess -- the order of the items is that of their addresses
// Leaf: ?IsLess@?$PKCTRUnkeyedList@UCStreamBuffer@@@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23360, 15 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B38F0 (CLoadingBufferList) and 0x012B3E80, the list class below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?PKCTRList_IsLess_00c23360@@YGHII@Z.
#include "libpk/CSoundEventLists.h"

template <class T>
int PKCTRUnkeyedList<T>::IsLess(const void* a, const void* b) const
{
    return a < b;
}

template int PKCTRUnkeyedList<CStreamBuffer>::IsLess(const void* a, const void* b) const;
