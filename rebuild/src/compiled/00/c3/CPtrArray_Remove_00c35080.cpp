// CPtrArray<CTableRow*>::Remove(CTableRow* entry) -- finds the last slot holding the row, shifts the later ones down and drops the count
// Leaf: ?Remove@?$CPtrArray@PAVCTableRow@@@@QAEXPAVCTableRow@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35080, 75 bytes, `ret 4`. Caller: CRowTable::Remove 0x00C34FF0; ~CRowTable 0x00C34E60 expands it.
// An absent row still lowers the count, as in retail.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CPTRARRAY_REMOVE
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

template void CPtrArray<CTableRow*>::Remove(CTableRow*);
