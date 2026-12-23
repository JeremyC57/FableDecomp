// PKCTRKeyedList<CItem, unsigned long, &CItem::GetKey>::IsKeyLess -- whether the key is below the item's key (unsigned)
// Leaf: ?IsKeyLess@?$PKCTRKeyedList@UCItem@@K$1??_9@$BA@AE@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A080, 24 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B1C40 (CItemKeyList) and 0x012B1D50, the keyed list between it and PKCTRList<CItem>. Class and slot map: libpk/PKCTRKeyedList.h; the item is CItem (libpk/CItem.h).
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the item type was CListItem and the parameters were the item's and the key's own; the container calls these slots with untyped words, so they take the header's const void*.
// Shape: the getter is the item's virtual slot 0, reached through the compiler's vcall thunk.
#include "libpk/CItemList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CItem, unsigned long, &CItem::GetKey>::IsKeyLess(const void* key, const void* item) const;
