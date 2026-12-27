// PKCTRUnkeyedList<CSoundAtmosChannel>::IsEqual -- whether the two are one object
// Leaf: ?IsEqual@?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2CE30, 18 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B46B8 (CSoundAtmosChannelList) and 0x012B4670, the list class below it. Classes: libpk/CSoundAtmos.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?PKCTRList_IsEqual_00c2ce30@@YG_NPAX0@Z.
#include "libpk/CSoundAtmos.h"

template <class T>
int PKCTRUnkeyedList<T>::IsEqual(const void* a, const void* b) const
{
    return a == b;
}

template int PKCTRUnkeyedList<CSoundAtmosChannel>::IsEqual(const void* a, const void* b) const;
