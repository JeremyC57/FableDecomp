// CEntryList::CEntryList() -- an empty table
// Leaf: ??0CEntryList@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34B30, 20 bytes. Stores class table 0x012B4FEC and clears the array.
// Callers: 0x00C1F8A0, 0x00C1FB00 and 0x00C1FD60, whose member at +8 it is.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

CEntryList::CEntryList()
{
}
