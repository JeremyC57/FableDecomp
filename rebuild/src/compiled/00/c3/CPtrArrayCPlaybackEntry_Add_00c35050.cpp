// CPtrArray<CTableRow*>::Add(CTableRow* entry) -- grow by one slot when full, store at the count, bump the count
// Leaf: ?Add@?$CPtrArray@PAVCTableRow@@@@QAEXPAVCTableRow@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35050, 39 bytes, `ret 4`. No caller: CRowTable::Insert 0x00C34F30 expands it.
// Callee: Grow 0x00C34D40.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

template void CPtrArray<CTableRow*>::Add(CTableRow*);
