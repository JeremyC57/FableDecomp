// PKCTRUnkeyedList<CSoundAtmosChannel>::IsLess -- the order of two channels: by their addresses
// Leaf: ?IsLess@?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2CE50, 15 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B46B8 (CSoundAtmosChannelList) and 0x012B4670, the list class below it. Classes: libpk/CSoundAtmos.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?PKCTRList_IsLess_00c2ce50@@YGHII@Z.
#include "libpk/CSoundAtmos.h"

template <class T>
int PKCTRUnkeyedList<T>::IsLess(const void* a, const void* b) const
{
    return a < b;
}

template int PKCTRUnkeyedList<CSoundAtmosChannel>::IsLess(const void* a, const void* b) const;
