// CHashedTableItem::GetKey() -- the address of the key, the name hash
// Leaf: ?GetKey@CHashedTableItem@@UAEPAXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FC40, 4 bytes. Slot 1 of vtable 0x012B3570, which CNamedTableItem (0x012B35DC) inherits.
// Slots 0 and 1 have the same body; read as the const and the plain overload (best guess, as in CHashedItem).
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

void* CHashedTableItem::GetKey()
{
    return &m_hash;
}
