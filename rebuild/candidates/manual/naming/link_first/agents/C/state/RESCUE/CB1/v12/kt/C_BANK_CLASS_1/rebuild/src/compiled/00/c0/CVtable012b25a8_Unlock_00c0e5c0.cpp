// CStreamSoundBank::Unlock(): the bank is loaded, its two long lists become arrays again.
// Leaf: ?Unlock@CStreamSoundBank@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0E5C0, 22 bytes.
// Identity: member of the sound bank (table 0x012B25A8); libpk has no PDB or RTTI, the name is descriptive. Called by CSoundSystem::LoadBank 0x00C08D40 after the load.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?Unlock@CVtable_012b25a8@@QAEXXZ.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

void CStreamSoundBank::Unlock()
{
    m_drivers.MorphToArray();
    m_deferredTriggers.MorphToArray();
}
