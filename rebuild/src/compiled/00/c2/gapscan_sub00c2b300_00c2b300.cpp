// PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::IsEqual -- whether two of the sound resources have the same number
// Leaf: ?IsEqual@?$PKCTRKeyedList@UCSoundResource@@K$1?GetNumber@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B300, 22 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B4268 (CResourceSoundList) and 0x012B4388, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsEqual_00c2b300@@YG_NPAUT@@0@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() == (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::IsEqual(const void* a, const void* b) const;
