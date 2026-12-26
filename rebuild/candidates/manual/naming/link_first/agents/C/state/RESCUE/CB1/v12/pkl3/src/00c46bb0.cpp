// PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@USRegionNode@@USRegionLookupKey@@$1?GetKey@1@QBEABU2@XZ@@UAEXPAV?$PKCTRList@USRegionNode@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46BB0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B7DF8 (CRegionNodeList) and 0x012B7DB0, the keyed list below it. Classes: libpk/CRegionNodeList.h, libpk/PKCTRKeyedList.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?TransferAllFrom_CItemCollectionOwner_00c46bb0@CItemCollectionOwner_00c46bb0@@QAEXPAUCItemSource@@@Z.
#include "libpk/CRegionNodeList.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>::TransferAllFrom(PKCTRList<SRegionNode>* source);
