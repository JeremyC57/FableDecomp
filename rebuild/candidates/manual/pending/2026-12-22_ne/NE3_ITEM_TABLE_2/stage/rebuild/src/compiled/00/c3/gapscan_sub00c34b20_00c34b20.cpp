// CEntryList::GetColumnCount(unsigned long row) -- 1: each row has one entry
// Leaf: ?GetColumnCount@CEntryList@@UAEKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34B20, 8 bytes, `ret 4`. Slot 4 of table 0x012B4FEC.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

unsigned long CEntryList::GetColumnCount(unsigned long)
{
    return 1;
}
