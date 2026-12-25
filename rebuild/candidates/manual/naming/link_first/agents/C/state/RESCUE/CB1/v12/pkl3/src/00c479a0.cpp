// PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRMultiKeyedList@VCAmbientTrigger@@K$1?GetTime@1@QBEABKXZ@@UAEXPAV?$PKCTRList@VCAmbientTrigger@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C479A0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B7F88 (CAmbientTriggerList) and 0x012B7EF8, the keyed list below it. Classes: libpk/CAmbientTriggerLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?TransferAllFrom@CAmbientTriggerList@@UAEXPAV?$PKCTRList@VCAmbientTrigger@@@@@Z.
#include "libpk/CAmbientTriggerLists.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::TransferAllFrom(PKCTRList<CAmbientTrigger>* source);
