// PKCTRUnkeyedList<CSoundAtmos>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRUnkeyedList@VCSoundAtmos@@@@UAEXPAV?$PKCTRList@VCSoundAtmos@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C156A0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B29B0 (CSoundAtmosList) and 0x012B2920, the list class below it. Classes: libpk/CSoundAtmos.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?TransferAllFrom_CItemCollectionOwner_00c156a0@CItemCollectionOwner_00c156a0@@QAEXPAUCItemSource@@@Z.
#include "libpk/CSoundAtmos.h"

template <class T>
void PKCTRUnkeyedList<T>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRUnkeyedList<CSoundAtmos>::TransferAllFrom(PKCTRList<CSoundAtmos>* source);
