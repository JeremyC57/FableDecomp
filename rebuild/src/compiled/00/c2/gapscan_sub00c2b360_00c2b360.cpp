// PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::IsKeyLess -- whether the key is below the sound resource's number
// Leaf: ?IsKeyLess@?$PKCTRKeyedList@UCSoundResource@@K$1?GetNumber@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B360, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B4268 (CResourceSoundList) and 0x012B4388, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsKeyLess_00c2b360@@YGHPAUA@@PAUB@@@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::IsKeyLess(const void* key, const void* item) const;
