// CSingleRowTable::GetType() -- the type code of the table: one row, many columns
// Leaf: ?GetType@CSingleRowTable@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34AF0, 6 bytes. Slot 0 of table 0x012B4FBC.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

unsigned long CSingleRowTable::GetType()
{
    return 0x20100;
}
