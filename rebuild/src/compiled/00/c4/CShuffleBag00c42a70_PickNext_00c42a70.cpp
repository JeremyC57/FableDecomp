// CTableRow::PickNext() -- a random entry other than the last pick: it changes places with the first one, which is the last pick
// Leaf: ?PickNext@CTableRow@@QAEPAUCTableEntry@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C42A70, 49 bytes. Callers: slot 7 of CSingleRowTable 0x00C34A80 and of CRowTable 0x00C34E40.
// Callee: the random index below n, 0x00C42A20.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

unsigned long __fastcall RandomBelow_00c42a70(unsigned long n);   // 0x00C42A20

CTableEntry* CTableRow::PickNext()
{
    if (m_entries.m_count > 1) {
        unsigned long index = RandomBelow_00c42a70(m_entries.m_count - 1) + 1;
        CBlendEntry* picked = m_entries.m_data[index];
        m_entries.m_data[index] = m_entries.m_data[0];
        m_entries.m_data[0] = picked;
    }
    return reinterpret_cast<CTableEntry*>(m_entries.m_data[0]);
}
