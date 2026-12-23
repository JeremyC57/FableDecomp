// CTableRow::Add(CTableEntry* entry) -- appends an entry
// Leaf: ?Add@CTableRow@@QAEXPAUCTableEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C42B50, 39 bytes, `ret 4`. Callers: 0x00C34A10 and 0x00C34F30 (twice).
// Callee: CPtrArray<CBlendEntry*>::Grow 0x00C1E640.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

void CTableRow::Add(CTableEntry* entry)
{
    m_entries.Add(reinterpret_cast<CBlendEntry*>(entry));
}
