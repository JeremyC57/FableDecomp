// CHashedItem::GetKey() -- the address of the key
// Leaf: ?GetKey@CHashedItem@@UAEPAXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F6A0, 4 bytes. Slot 1 of table 0x012B3474.
// Slots 0 and 1 have the same body; read as the const and the plain overload (best guess).
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

void* CHashedItem::GetKey()
{
    return &m_hash;
}
