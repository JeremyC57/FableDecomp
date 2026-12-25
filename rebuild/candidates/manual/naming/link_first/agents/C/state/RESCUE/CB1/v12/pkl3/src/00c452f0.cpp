// PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRMultiKeyedList@VCAmbientEvent@@K$1?GetDueTime@1@QBEABKXZ@@UAEXPAV?$PKCTRList@VCAmbientEvent@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C452F0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B7CA0 (CAmbientEventList) and 0x012B7C10, the keyed list below it. Classes: libpk/CAmbientEventList.h, libpk/PKCTRKeyedList.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?TransferAllFrom@CAmbientEventList@@UAEXPAV?$PKCTRList@VCAmbientEvent@@@@@Z.
#include "libpk/CAmbientEventList.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::TransferAllFrom(PKCTRList<CAmbientEvent>* source);
