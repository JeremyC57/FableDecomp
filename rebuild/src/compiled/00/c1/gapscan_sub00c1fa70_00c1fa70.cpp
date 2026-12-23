// CHashedRowItem::GetKey() const -- the address of the key, the name hash
// Leaf: ?GetKey@CHashedRowItem@@UBEPBXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FA70, 4 bytes. Slot 0 of vtable 0x012B3528, which CNamedRowItem (0x012B3594) inherits.
// Slots 0 and 1 have the same body; read as the const and the plain overload (best guess, as in CHashedItem).
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

const void* CHashedRowItem::GetKey() const
{
    return &m_hash;
}
