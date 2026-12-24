// PKCTRKeyedList<CDeferredTrigger, unsigned long, &CDeferredTrigger::GetKey>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@UCDeferredTrigger@@K$1?GetKey@1@QBEABKXZ@@UAEXPAV?$PKCTRList@UCDeferredTrigger@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F7D0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B23A0 (CDeferredTriggerList) and 0x012B24D0, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?TransferAllFrom@CEventList@@UAEXPAV?$PKCTRList@UCQueuedEvent@@@@@Z.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRKeyedList<CDeferredTrigger, unsigned long, &CDeferredTrigger::GetKey>::TransferAllFrom(PKCTRList<CDeferredTrigger>* source);
