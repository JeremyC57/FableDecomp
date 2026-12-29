// CSoundSystem::DeleteBank(CStreamSoundBank* bank): stops everything that uses the bank, closes its file and deletes it.
// Leaf: ?DeleteBank@CSoundSystem@@QAEXPAVCStreamSoundBank@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C08940, 149 bytes.
// Identity: member of the sound system (table 0x012B1E24): it reads the event manager at +0x38, the item dispatcher at +0x3C and the atmosphere system at +0x64. Called by CStreamSoundBank::DeleteMe 0x00C0E970 and DeleteAllBanks 0x00C08A00. Descriptive.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?Process@CEventQueue_00c08940@@QAEXPAUCEvent_00c08940@@@Z.
#define FABLE_RETAIL_CSOUNDSYSTEM_ATMOS_CLASS
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_RELEASE_BANK
#include "libpk/CStreamSoundBank.h"
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundAtmos.h"
#include "libpk/CAudioFile.h"
#include "libpk/CSoundSystemOwner.h"

extern PKCCriticalSection g_soundSystemLock;                              // 0x0143BB14

void CSoundSystem::DeleteBank(CStreamSoundBank* bank)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (Atmos)
        static_cast<PKCDeferredBank*>(Atmos)->DeleteBankChannels(bank);
    EventManager->ReleaseBank(bank);
    m_items.ReleaseBank(bank);
    if (bank->m_pStream) {
        reinterpret_cast<CAudioFile*>(bank->m_pStream)->Close();
        bank->m_pStream = 0;
    }
    delete bank;
}
