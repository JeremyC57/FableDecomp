// PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@VCSoundControl@@K$1??_9@$BA@AE@@UAEXPAV?$PKCTRList@VCSoundControl@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24DE0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B3F10 (CSoundControlList) and 0x012B3C40, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?TransferAllFrom@CSoundControlList@@UAEXPAV?$PKCTRList@VCSoundControl@@@@@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::TransferAllFrom(PKCTRList<CSoundControl>* source);
