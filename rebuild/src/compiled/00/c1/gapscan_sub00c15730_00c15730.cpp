// PKCTRUnkeyedList<CSoundAtmos>::IsLess -- the order of two atmospheres: by their addresses
// Leaf: ?IsLess@?$PKCTRUnkeyedList@VCSoundAtmos@@@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15730, 15 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B29B0 (CSoundAtmosList) and 0x012B2920, the list class below it. Classes: libpk/CSoundAtmos.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?PKCTRList_IsLess_00c15730@@YGHII@Z.
#include "libpk/CSoundAtmos.h"

template <class T>
int PKCTRUnkeyedList<T>::IsLess(const void* a, const void* b) const
{
    return a < b;
}

template int PKCTRUnkeyedList<CSoundAtmos>::IsLess(const void* a, const void* b) const;
