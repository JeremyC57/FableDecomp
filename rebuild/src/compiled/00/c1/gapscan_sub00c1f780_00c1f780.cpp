// CKeyedItem::GetKey() -- the address of the key
// Leaf: ?GetKey@CKeyedItem@@UAEPAXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F780, 4 bytes. Slot 1 of table 0x012B3498.
// Slots 0 and 1 have the same body; read as the const and the plain overload (best guess).
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

void* CKeyedItem::GetKey()
{
    return &m_key;
}
