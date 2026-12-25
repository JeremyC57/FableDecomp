// PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRMultiKeyedList@UCResourceWorld@@PAX$1?GetOwner@1@QBEABQAXXZ@@UAEXPAV?$PKCTRList@UCResourceWorld@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B530, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B42F8 (CResourceOwnerIndex) and 0x012B4418, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?TransferAllFrom@CResourceOwnerIndex@@UAEXPAV?$PKCTRList@UCResourceWorld@@@@@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::TransferAllFrom(PKCTRList<CResourceWorld>* source);
