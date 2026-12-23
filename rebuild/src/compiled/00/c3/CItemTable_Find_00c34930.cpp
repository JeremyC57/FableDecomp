// CItemTable::Find(long key, unsigned long* pRow, unsigned long* pColumn) -- the first entry whose target carries the key: 1 and its position, or 0
// Leaf: ?Find@CItemTable@@UAEJJPAK0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34930, 124 bytes, `ret 0xc`. Slot 10 of table 0x012B3444, inherited by the four table classes.
// Shape: the out-words are the loop counters.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

struct CTableTarget {
    unsigned char _pad00[4];
    long          m_key;                            // +0x04
};
struct CTableEntry {
    unsigned char _pad00[4];
    CTableTarget* m_pTarget;                        // +0x04
};

long CItemTable::Find(long key, unsigned long* pRow, unsigned long* pColumn)
{
    for (*pRow = 0; *pRow < GetRowCount(); ++*pRow)
        for (*pColumn = 0; *pColumn < GetColumnCount(*pRow); ++*pColumn)
            if (GetAt(*pRow, *pColumn)->m_pTarget->m_key == key)
                return 1;
    return 0;
}
