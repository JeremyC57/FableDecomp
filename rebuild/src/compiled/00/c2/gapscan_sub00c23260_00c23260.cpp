// PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::IsKeyLess -- whether the key is below the stream buffer's user count
// Leaf: ?IsKeyLess@?$PKCTRMultiKeyedList@UCStreamBuffer@@K$1?GetUsers@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23260, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B38A8 (CBusyBufferList) and 0x012B3E38, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?PKCTRList_IsKeyLess_00c23260@@YGHPAUA@@PAUB@@@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::IsKeyLess(const void* key, const void* item) const;
