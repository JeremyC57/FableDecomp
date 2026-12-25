// PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRMultiKeyedList@UCLoadMessage@@K$1?GetSequence@1@QBEABKXZ@@UAEXPAV?$PKCTRList@UCLoadMessage@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30CA0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B4CC0 (CLoadMessageList) and 0x012B4C78, the keyed list below it. Classes: libpk/CLoadMessageList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?TransferAllFrom@CLoadLog@@UAEXPAV?$PKCTRList@UCLoadMessage@@@@@Z.
#include "libpk/CLoadMessageList.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::TransferAllFrom(PKCTRList<CLoadMessage>* source);
