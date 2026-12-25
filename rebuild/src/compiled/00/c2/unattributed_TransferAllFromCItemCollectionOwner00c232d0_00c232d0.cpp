// PKCTRUnkeyedList<CStreamBuffer>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRUnkeyedList@UCStreamBuffer@@@@UAEXPAV?$PKCTRList@UCStreamBuffer@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C232D0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B38F0 (CLoadingBufferList) and 0x012B3E80, the list class below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?TransferAllFrom_CItemCollectionOwner_00c232d0@CItemCollectionOwner_00c232d0@@QAEXPAUCItemSource@@@Z.
#include "libpk/CSoundEventLists.h"

template <class T>
void PKCTRUnkeyedList<T>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRUnkeyedList<CStreamBuffer>::TransferAllFrom(PKCTRList<CStreamBuffer>* source);
