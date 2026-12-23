// CSingleItemTable::CSingleItemTable() -- an empty table
// Leaf: ??0CSingleItemTable@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35170, 16 bytes. Stores class table 0x012B504C and clears the entry at +4.
// Callers: the item constructors 0x00C1F640, 0x00C1F720 and 0x00C20230 build their member at +8 with it.
// Flags: /EHsc
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

CSingleItemTable::CSingleItemTable()
    : m_pEntry(0)
{
}
