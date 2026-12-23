// CTableRow::~CTableRow() -- removes the entries from the last one on, then frees the array
// Leaf: ??1CTableRow@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C42AD0, 122 bytes. Callers: 0x00C349C0, 0x00C34E60, 0x00C34FF0 and the deleting helper 0x00C34CD0.
// Shape: Remove is expanded in the loop, then the destructor of the array.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CPTRARRAY_REMOVE
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

CTableRow::~CTableRow()
{
    for (unsigned long count = m_entries.m_count; count != 0; count = m_entries.m_count)
        m_entries.Remove(m_entries.m_data[count - 1]);
}
