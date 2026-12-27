// PKCTRUnkeyedList<CSoundResource>::IsEqual -- whether the two are one object
// Leaf: ?IsEqual@?$PKCTRUnkeyedList@UCSoundResource@@@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C454B0, 18 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B7CE8 (CAmbientSoundList) and 0x012B7C58, the list class below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsEqual_00c454b0@@YG_NPAX0@Z.
#include "libpk/CResourceLists.h"

template <class T>
int PKCTRUnkeyedList<T>::IsEqual(const void* a, const void* b) const
{
    return a == b;
}

template int PKCTRUnkeyedList<CSoundResource>::IsEqual(const void* a, const void* b) const;
