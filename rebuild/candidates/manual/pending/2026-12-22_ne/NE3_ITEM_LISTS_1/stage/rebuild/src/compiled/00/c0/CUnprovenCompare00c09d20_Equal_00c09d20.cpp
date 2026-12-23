// PKCTRKeyedList<CItem, unsigned long, &CItem::GetHash>::IsEqual -- whether two items have the same hash
// Leaf: ?IsEqual@?$PKCTRKeyedList@UCItem@@K$1??_9@$B3AE@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09D20, 36 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B1B78 (CItemList) and 0x012B1D98, the keyed list between it and PKCTRList<CItem>. Class and slot map: libpk/PKCTRKeyedList.h; the item is CItem (libpk/CItem.h).
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the item type was CListItem and the parameters were the item's and the key's own; the container calls these slots with untyped words, so they take the header's const void*.
// Shape: the getter is the item's virtual slot 1, reached through the compiler's vcall thunk.
#include "libpk/CItemList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    V x = (static_cast<const T*>(a)->*Getter)();
    V y = (static_cast<const T*>(b)->*Getter)();
    return x == y;
}

template int PKCTRKeyedList<CItem, unsigned long, &CItem::GetHash>::IsEqual(const void* a, const void* b) const;
