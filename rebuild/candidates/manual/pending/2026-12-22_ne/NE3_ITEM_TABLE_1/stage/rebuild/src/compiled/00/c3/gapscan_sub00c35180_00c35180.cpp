// CSingleItemTable::GetType() -- the type code of the one-entry table
// Leaf: ?GetType@CSingleItemTable@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35180, 6 bytes. Slot 0 of table 0x012B504C.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

unsigned long CSingleItemTable::GetType()
{
    return 0x10100;
}
