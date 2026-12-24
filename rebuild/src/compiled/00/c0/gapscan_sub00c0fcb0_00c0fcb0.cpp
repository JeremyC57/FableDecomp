// PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>::IsLess -- whether the first buffered sample's position is below the second's (unsigned)
// Leaf: ?IsLess@?$PKCTRKeyedList@UCBufferedSample@@K$1?GetPosition@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0FCB0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B2560 (CBufferedSampleList) and 0x012B2440, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?PKCTRList_IsLess_00c0fcb0@@YGHPAUT@@0@Z.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>::IsLess(const void* a, const void* b) const;
