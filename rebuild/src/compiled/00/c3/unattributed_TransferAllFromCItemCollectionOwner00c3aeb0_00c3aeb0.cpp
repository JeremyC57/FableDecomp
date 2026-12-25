// PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@USDriverIndexNode@@K$1?GetKey@1@QBEABKXZ@@UAEXPAV?$PKCTRList@USDriverIndexNode@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3AEB0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B5578 (CDriverIndexList) and 0x012B5530, the keyed list below it. Classes: libpk/CIndexNodeLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?TransferAllFrom@CDriverIndexList@@UAEXPAV?$PKCTRList@USDriverIndexNode@@@@@Z.
#include "libpk/CIndexNodeLists.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::TransferAllFrom(PKCTRList<SDriverIndexNode>* source);
