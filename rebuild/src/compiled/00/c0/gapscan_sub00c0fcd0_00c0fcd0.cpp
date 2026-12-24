// PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>::IsKeyEqual -- whether the buffered sample has the position given as the key
// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@UCBufferedSample@@K$1?GetPosition@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0FCD0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B2560 (CBufferedSampleList) and 0x012B2440, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?PKCTRList_IsKeyEqual_00c0fcd0@@YG_NPAUA@@PAUB@@@Z.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>::IsKeyEqual(const void* key, const void* item) const;
