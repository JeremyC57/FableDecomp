// CSingleItemTable::CSingleItemTable() -- the one-entry item table: its vtable (0x012B504C) and an empty entry at +4
// Leaf: ??0CSingleItemTable@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35170, 16 bytes.
// Identity: it installs the vtable whose slots 3, 4 and 8 are the landed CSingleItemTable::Insert 0x00C350F0, GetColumnCount
//   0x00C35120 and Remove 0x00C35160, and slots 9 / 10 CItemTable::Validate / Find. It was landed as
//   CBaseIntelligentPointer::CBaseIntelligentPointer, the name of 0x00A01B10. Descriptive (libpk, no PDB or RTTI).
#include "libpk/CItemTable.h"
CSingleItemTable::CSingleItemTable()
    : m_pEntry(0)
{
}
