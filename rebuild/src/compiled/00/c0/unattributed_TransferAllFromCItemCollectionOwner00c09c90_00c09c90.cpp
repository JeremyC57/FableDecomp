// PKCTRKeyedList<CItem, unsigned long, &CItem::GetHash>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@UCItem@@K$1??_9@$B3AE@@UAEXPAV?$PKCTRList@UCItem@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09C90, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B1B78 (CItemList) and 0x012B1D98, the keyed list between it and PKCTRList<CItem>. The body is that of 0x00C2DEB0, the same slot of the keyed list over CSegment.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the class was CItemCollectionOwner_00c09c90, a model of this row alone.
#include "libpk/CItemList.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRKeyedList<CItem, unsigned long, &CItem::GetHash>::TransferAllFrom(PKCTRList<CItem>* source);
