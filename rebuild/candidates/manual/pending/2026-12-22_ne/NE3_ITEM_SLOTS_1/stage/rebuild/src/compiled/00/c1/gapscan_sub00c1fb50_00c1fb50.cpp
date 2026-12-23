// CHashedListItem::GetKey() const -- the address of the key, the name hash
// Leaf: ?GetKey@CHashedListItem@@UBEPBXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FB50, 4 bytes. Slot 0 of vtable 0x012B354C, which CNamedListItem (0x012B35B8) inherits.
// Slots 0 and 1 have the same body; read as the const and the plain overload (best guess, as in CHashedItem).
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

const void* CHashedListItem::GetKey() const
{
    return &m_hash;
}
