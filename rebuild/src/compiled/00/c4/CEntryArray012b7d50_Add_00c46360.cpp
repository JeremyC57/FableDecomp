// CRegionCopier::Visit(const SRegionEntry& entry) -- append the visited 12-byte entry to the destination (+4) at the running index (+8): its cell, then its first word, then the index goes up
// Leaf: ?Visit@CRegionCopier@@UAEXABUSRegionEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46360, 55 bytes, thiscall `ret 4`.
// Identity: slot 0 of the two-slot vtable 0x012B7D58 (slot 1 its scalar deleting destructor 0x00C46500); CRegionSnapshot's constructor 0x00C46400 builds the visitor
//   and runs it over the region map. libpk has no PDB or RTTI; the class name is descriptive. Was the stand-in CEntryArray_012b7d50::Add.
// Shape: the cell is copied first through `m_pDest[m_index]`, then the first word with destination and index re-read (the cell stores may alias them), then `++m_index` re-read.
#include "libpk/CRegionVisitors.h"

void CRegionCopier::Visit(const SRegionEntry& entry)
{
    m_pDest[m_index].m_cell = entry.m_cell;
    m_pDest[m_index].m_visited = entry.m_visited;
    ++m_index;
}
