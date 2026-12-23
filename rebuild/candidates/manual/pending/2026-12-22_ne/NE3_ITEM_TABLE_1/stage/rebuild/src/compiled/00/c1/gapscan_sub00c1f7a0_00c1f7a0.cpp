// CKeyedItem::GetKeyType() -- the kind of key: 1, a long id
// Leaf: ?GetKeyType@CKeyedItem@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F7A0, 6 bytes. Slot 4 of table 0x012B3498.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

unsigned long CKeyedItem::GetKeyType()
{
    return 1;
}
