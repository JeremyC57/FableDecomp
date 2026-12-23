// CItemTable::GetMaxColumnCount() -- returns -1
// Leaf: ?GetMaxColumnCount@CItemTable@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EDD0, 4 bytes. Slot 2 of all item tables.
// The name is a guess from the neighbouring slots GetRowCount and GetColumnCount: the body returns -1, no override and no caller was found.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

long CItemTable::GetMaxColumnCount()
{
    return -1;
}
