// CTableRow::GetAt(unsigned long index) -- the entry at the index
// Leaf: ?GetAt@CTableRow@@QAEPAUCTableEntry@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C42AB0, 12 bytes, `ret 4`. Callers: 0x00C34A70 and 0x00C34E20.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

CTableEntry* CTableRow::GetAt(unsigned long index)
{
    return reinterpret_cast<CTableEntry*>(m_entries.m_data[index]);
}
