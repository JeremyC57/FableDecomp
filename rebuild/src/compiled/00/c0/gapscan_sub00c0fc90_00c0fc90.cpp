// PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>::IsEqual -- whether two buffered samples have the same position
// Leaf: ?IsEqual@?$PKCTRKeyedList@UCBufferedSample@@K$1?GetPosition@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0FC90, 22 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B2560 (CBufferedSampleList) and 0x012B2440, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?PKCTRList_IsEqual_00c0fc90@@YG_NPAUT@@0@Z.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() == (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>::IsEqual(const void* a, const void* b) const;
