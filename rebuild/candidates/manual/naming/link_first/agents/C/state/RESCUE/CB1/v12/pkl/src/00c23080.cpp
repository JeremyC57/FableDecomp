// PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::FindByKey -- asks the container (+4, its slot 8) for the first stream buffer with this last use
// Leaf: ?FindByKey@?$PKCTRKeyedList@UCStreamBuffer@@K$1?GetLastUse@1@QBEABKXZ@@UAEPAUCStreamBuffer@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23080, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B3860 (CIdleBufferList) and 0x012B3DF0, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?FindByKey@CVtable_012b3860@@UAEPAVCUnprovenListItem_012b3a38@@PBX@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CStreamBuffer* PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::FindByKey(const unsigned long& key);
