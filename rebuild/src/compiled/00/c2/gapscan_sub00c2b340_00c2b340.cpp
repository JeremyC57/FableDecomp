// PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::IsKeyEqual -- whether the sound resource has the number given as the key
// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@UCSoundResource@@K$1?GetNumber@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B340, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B4268 (CResourceSoundList) and 0x012B4388, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsKeyEqual_00c2b340@@YG_NPAUA@@PAUB@@@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::IsKeyEqual(const void* key, const void* item) const;
