// CAudioParamBlock::SetGainSendFader(unsigned int fader, float gain, float time) -- under the audio lock: the gain fader below 16 starts a ramp to `gain` over `time`; the event manager and the music player take the new gains
// Leaf: ?SetGainSendFader@CAudioParamBlock@@UAEXIMM@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0B380, 150 bytes. Slot 0 of the class table 0x012B1E84.
// Name: slot 0 of LHA::CMixer in the type records of FableWin.pdb and Ego_r.pdb; the class CAudioParamBlock is descriptive.
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?SetSlot@CAudioParamBlock@@QAEXKPAX0@Z.
#define FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CAudioParamBlock.h"
#include "libpk/CSoundPlayer.h"
extern PKCCriticalSection g_lock_0143bb14;                  // 0x0143BB14

struct CLockedFlagOwner_00c11180 { void SetFlagBit1(); };           // 0x00C11180
struct CSoundSystem {
    unsigned char _pad[0x38];
    CLockedFlagOwner_00c11180* m_pDisplay;                         // +0x38 the event manager
    unsigned char _pad2[0x24];
    CSoundPlayer* Player;                                          // +0x60
};

void CAudioParamBlock::SetGainSendFader(unsigned int fader, float gain, float time)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    if (fader < 16) {
        m_gains[fader].SetTarget(gain, 0.0f, time);
        m_soundSystem->m_pDisplay->SetFlagBit1();
        if (m_soundSystem->Player)
            m_soundSystem->Player->UpdateGain();
    }
}
