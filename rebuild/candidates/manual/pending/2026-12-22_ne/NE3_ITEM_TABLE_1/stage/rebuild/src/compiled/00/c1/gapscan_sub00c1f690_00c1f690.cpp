// CHashedItem::GetKey() const -- the address of the key
// Leaf: ?GetKey@CHashedItem@@UBEPBXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F690, 4 bytes. Slot 0 of table 0x012B3474.
// Slots 0 and 1 have the same body; read as the const and the plain overload (best guess).
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

const void* CHashedItem::GetKey() const
{
    return &m_hash;
}
