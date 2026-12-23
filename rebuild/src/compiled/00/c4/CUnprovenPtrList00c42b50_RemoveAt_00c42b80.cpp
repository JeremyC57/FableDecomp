// CTableRow::RemoveAt(unsigned long index) -- removes the entry at the index, by value
// Leaf: ?RemoveAt@CTableRow@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C42B80, 18 bytes. Callers: 0x00C34A90 and 0x00C34FF0.
// Callee: a tail jump to CPtrArray<CBlendEntry*>::Remove 0x00C1E900.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

void CTableRow::RemoveAt(unsigned long index)
{
    m_entries.Remove(m_entries.m_data[index]);
}
