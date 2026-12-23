// CRowTable::GetType() -- the type code of the table: many rows, many columns
// Leaf: ?GetType@CRowTable@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35040, 6 bytes. Slot 0 of table 0x012B501C.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

unsigned long CRowTable::GetType()
{
    return 0x20200;
}
