// CKeyedListItem::GetKey() const -- the address of the key, the long key
// Leaf: ?GetKey@CKeyedListItem@@UBEPBXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F8F0, 4 bytes. Slot 0 of vtable 0x012B34E0, its only reference.
// Slots 0 and 1 have the same body; read as the const and the plain overload (best guess, as in CHashedItem).
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

const void* CKeyedListItem::GetKey() const
{
    return &m_key;
}
