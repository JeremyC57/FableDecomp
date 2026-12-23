// CEntryList::GetType() -- the type code of the table: many rows, one column
// Leaf: ?GetType@CEntryList@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34CA0, 6 bytes. Slot 0 of table 0x012B4FEC.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

unsigned long CEntryList::GetType()
{
    return 0x10200;
}
