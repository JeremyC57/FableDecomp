// PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::IsLess -- whether the number of the first sound resource is below that of the second
// Leaf: ?IsLess@?$PKCTRKeyedList@UCSoundResource@@K$1?GetNumber@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B320, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B4268 (CResourceSoundList) and 0x012B4388, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsLess_00c2b320@@YGHPAUT@@0@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::IsLess(const void* a, const void* b) const;
