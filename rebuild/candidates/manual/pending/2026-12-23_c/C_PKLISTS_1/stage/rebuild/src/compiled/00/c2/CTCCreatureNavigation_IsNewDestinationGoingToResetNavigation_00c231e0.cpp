// PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::FindByKey -- asks the container (+4, its slot 8) for the first stream buffer with this user count
// Leaf: ?FindByKey@?$PKCTRMultiKeyedList@UCStreamBuffer@@K$1?GetUsers@1@QBEABKXZ@@UAEPAUCStreamBuffer@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C231E0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B38A8 (CBusyBufferList) and 0x012B3E38, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?FindByKey@CVtable_012b38a8@@UAEPAVCUnprovenListItem_012b3a38@@PBX@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CStreamBuffer* PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::FindByKey(const unsigned long& key);
