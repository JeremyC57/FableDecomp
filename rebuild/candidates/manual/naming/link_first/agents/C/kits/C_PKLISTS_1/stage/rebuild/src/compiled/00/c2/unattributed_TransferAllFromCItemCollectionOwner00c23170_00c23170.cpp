// PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRMultiKeyedList@UCStreamBuffer@@K$1?GetUsers@1@QBEABKXZ@@UAEXPAV?$PKCTRList@UCStreamBuffer@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23170, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B38A8 (CBusyBufferList) and 0x012B3E38, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?TransferAllFrom@CVtable_012b38a8@@UAEXPAV?$PKCTRList@VCUnprovenListItem_012b3a38@@@@@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::TransferAllFrom(PKCTRList<CStreamBuffer>* source);
