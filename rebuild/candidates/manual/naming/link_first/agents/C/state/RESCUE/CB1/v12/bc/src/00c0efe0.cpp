// CFindDriverByIndex::Visit(CDriver* driver): counts the drivers and keeps the one with the wanted index.
// Leaf: ?Visit@CFindDriverByIndex@@UAEXPAUCDriver@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0EFE0, 22 bytes.
// Identity: slot 0 of table 0x012B2240; CStreamSoundBank::GetDriver 0x00C0EA70 builds the visitor. Descriptive: libpk has no PDB or RTTI.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?Visit@CVtable_012b2240@@UAEXPAPAX@Z.
#define FABLE_RETAIL_CDRIVERVISITOR_CLASSES
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"
#include "libpk/CSoundSystemVisitors.h"

void CFindDriverByIndex::Visit(CDriver* driver)
{
    if (m_count == m_index)
        m_pFound = driver;
    ++m_count;
}
