// PKCTRUnkeyedList<CSoundAtmos>::IsEqual -- whether the two are one object
// Leaf: ?IsEqual@?$PKCTRUnkeyedList@VCSoundAtmos@@@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15710, 18 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B29B0 (CSoundAtmosList) and 0x012B2920, the list class below it. Classes: libpk/CSoundAtmos.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?PKCTRList_IsEqual_00c15710@@YG_NPAX0@Z.
#include "libpk/CSoundAtmos.h"

template <class T>
int PKCTRUnkeyedList<T>::IsEqual(const void* a, const void* b) const
{
    return a == b;
}

template int PKCTRUnkeyedList<CSoundAtmos>::IsEqual(const void* a, const void* b) const;
