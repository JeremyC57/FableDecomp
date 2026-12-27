// PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@UCResourceWorld@@K$1?GetHandle@1@QBEABKXZ@@UAEXPAV?$PKCTRList@UCResourceWorld@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B3D0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B42B0 (CResourceKeyIndex) and 0x012B43D0, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?TransferAllFrom@CResourceKeyIndex@@UAEXPAV?$PKCTRList@UCResourceEntry@@@@@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::TransferAllFrom(PKCTRList<CResourceWorld>* source);
