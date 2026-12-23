// CPtrArray<CTableRow*>::~CPtrArray() -- free the pointer block
// Leaf: ??1?$CPtrArray@PAVCTableRow@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34D00, 26 bytes. Used by the unwind funclet 0x01214388 of ~CRowTable.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

template CPtrArray<CTableRow*>::~CPtrArray();
