// CStreamSoundBank::GetAlignment(): the block size of the bank file, 1 without a file.
// Leaf: ?GetAlignment@CStreamSoundBank@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0E6E0, 21 bytes.
// Identity: member of the sound bank (table 0x012B25A8); libpk has no PDB or RTTI, the name is descriptive. Called by CSoundSystem::LoadBank 0x00C08D40.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?GetAlignment@CMemoryArena@@QBEKXZ.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

unsigned long CStreamSoundBank::GetAlignment() const
{
    if (!m_pStream)
        return 1;
    return m_pStream->GetBlockSize();
}
