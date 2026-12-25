// PKCTRUnkeyedList<CStreamBuffer>::IsEqual -- whether the two are one object
// Leaf: ?IsEqual@?$PKCTRUnkeyedList@UCStreamBuffer@@@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23340, 18 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B38F0 (CLoadingBufferList) and 0x012B3E80, the list class below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?PKCTRList_IsEqual_00c23340@@YG_NPAX0@Z.
#include "libpk/CSoundEventLists.h"

template <class T>
int PKCTRUnkeyedList<T>::IsEqual(const void* a, const void* b) const
{
    return a == b;
}

template int PKCTRUnkeyedList<CStreamBuffer>::IsEqual(const void* a, const void* b) const;
