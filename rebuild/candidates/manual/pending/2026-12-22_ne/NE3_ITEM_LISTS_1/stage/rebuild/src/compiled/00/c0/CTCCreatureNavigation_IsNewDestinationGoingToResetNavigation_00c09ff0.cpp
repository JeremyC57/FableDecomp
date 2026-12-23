// PKCTRKeyedList<CItem, unsigned long, &CItem::GetKey>::FindByKey -- asks the container (+4, its slot 8) for the item with this key
// Leaf: ?FindByKey@?$PKCTRKeyedList@UCItem@@K$1??_9@$BA@AE@@UAEPAUCItem@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09FF0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B1C40 (CItemKeyList) and 0x012B1D50, the keyed list between it and PKCTRList<CItem>. The body is that of 0x00C2DF20, the same slot of the keyed list over CSegment.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the self was ?ForwardToMemberVirtual_00c09ff0@T@@QAEXH@Z, a generated link-only stand-in.
#include "libpk/CItemList.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CItem* PKCTRKeyedList<CItem, unsigned long, &CItem::GetKey>::FindByKey(const unsigned long& key);
