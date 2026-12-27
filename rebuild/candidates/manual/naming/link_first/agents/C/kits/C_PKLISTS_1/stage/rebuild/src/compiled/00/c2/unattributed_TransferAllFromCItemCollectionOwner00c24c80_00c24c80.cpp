// PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@VCPooledResource@@K$1??_9@$BA@AE@@UAEXPAV?$PKCTRList@VCPooledResource@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24C80, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B3EC8 (CPooledResourceList) and 0x012B3BF8, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?TransferAllFrom@CPooledResourceList@@UAEXPAV?$PKCTRList@VCPooledResource@@@@@Z.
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

template void PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::TransferAllFrom(PKCTRList<CPooledResource>* source);
