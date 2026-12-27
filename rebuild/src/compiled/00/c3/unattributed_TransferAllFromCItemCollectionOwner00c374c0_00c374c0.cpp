// PKCTRUnkeyedList<CResourceWorld>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRUnkeyedList@UCResourceWorld@@@@UAEXPAV?$PKCTRList@UCResourceWorld@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C374C0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B51F0 (CResourceWorldList) and 0x012B5238, the list class below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?TransferAllFrom_CItemCollectionOwner_00c374c0@CItemCollectionOwner_00c374c0@@QAEXPAUCItemSource@@@Z.
#include "libpk/CResourceLists.h"

template <class T>
void PKCTRUnkeyedList<T>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRUnkeyedList<CResourceWorld>::TransferAllFrom(PKCTRList<CResourceWorld>* source);
