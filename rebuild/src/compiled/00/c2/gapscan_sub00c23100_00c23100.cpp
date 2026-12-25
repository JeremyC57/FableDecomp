// PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::IsKeyLess -- whether the key is below the stream buffer's last use
// Leaf: ?IsKeyLess@?$PKCTRKeyedList@UCStreamBuffer@@K$1?GetLastUse@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23100, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B3860 (CIdleBufferList) and 0x012B3DF0, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?IsKeyLess@CVtable_012b3860@@UBEHPBX0@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::IsKeyLess(const void* key, const void* item) const;
