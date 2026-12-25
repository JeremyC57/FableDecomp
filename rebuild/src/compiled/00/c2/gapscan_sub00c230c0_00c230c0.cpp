// PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::IsLess -- whether the last use of the first stream buffer is below that of the second
// Leaf: ?IsLess@?$PKCTRKeyedList@UCStreamBuffer@@K$1?GetLastUse@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C230C0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B3860 (CIdleBufferList) and 0x012B3DF0, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?IsLess@CVtable_012b3860@@UBEHPBX0@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::IsLess(const void* a, const void* b) const;
