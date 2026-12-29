// CSoundSystem::DeleteAllBanks().
// Leaf: ?DeleteAllBanks@CSoundSystem@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C08A00, 118 bytes.
// Identity: member of the sound system (table 0x012B1E24) that empties its list of banks at +4; called by its destructor 0x00C09380. Descriptive; it was ProcessAll.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?ProcessAll@CEventQueue_00c08a00@@QAEXXZ.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundSystemOwner.h"

extern PKCCriticalSection g_soundSystemLock;                              // 0x0143BB14

void CSoundSystem::DeleteAllBanks()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    for (CStreamSoundBank* bank = m_banks.GetFirst(); bank; bank = m_banks.GetFirst())
        DeleteBank(bank);
}
