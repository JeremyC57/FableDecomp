// CHashedItem::GetKeyType() -- the kind of key: 2, a name hash
// Leaf: ?GetKeyType@CHashedItem@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F6C0, 6 bytes. Slot 4 of table 0x012B3474.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

unsigned long CHashedItem::GetKeyType()
{
    return 2;
}
