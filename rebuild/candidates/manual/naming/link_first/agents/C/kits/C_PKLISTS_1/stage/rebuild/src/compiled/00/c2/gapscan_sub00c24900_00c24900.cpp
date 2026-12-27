// PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::IsKeyEqual -- whether the playback has the priority given as the key
// Leaf: ?IsKeyEqual@?$PKCTRMultiKeyedList@UCCodaPlayback@@K$1?GetPriority@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24900, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B3B58 (CPlaybackPriorityList) and 0x012B3D60, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?PKCTRList_IsKeyEqual_00c24900@@YG_NPAUA@@PAUB@@@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::IsKeyEqual(const void* key, const void* item) const;
