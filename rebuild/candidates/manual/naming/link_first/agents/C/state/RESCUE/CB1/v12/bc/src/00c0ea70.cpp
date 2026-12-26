// CStreamSoundBank::GetDriver(unsigned long index): the driver with this index, found by walking the list.
// Leaf: ?GetDriver@CStreamSoundBank@@QAEPAUCDriver@@K@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0EA70, 86 bytes.
// Identity: member of the sound bank (table 0x012B25A8); libpk has no PDB or RTTI, the name is descriptive. Called by GetAudioDriver 0x00C0EB70.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?Init@CHobbeTorrent@@QAEJPAX@Z.
#define FABLE_RETAIL_CDRIVERVISITOR_CLASSES
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"
#include "libpk/CSoundSystemVisitors.h"

CDriver* CStreamSoundBank::GetDriver(unsigned long index)
{
    CFindDriverByIndex visitor(index);
    m_drivers.ForEach(&visitor);
    return visitor.m_pFound;
}
