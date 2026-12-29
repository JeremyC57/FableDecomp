// CAudioParamBlock::SetGainSendFader(unsigned int fader, float gain, float time) -- under the audio lock: the gain fader below 16 starts a ramp to `gain` over `time`; the event manager and the music player take the new gains
// Leaf: ?SetGainSendFader@CAudioParamBlock@@UAEXIMM@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0B380, 150 bytes. Slot 0 of the class table 0x012B1E84.
// Name: slot 0 of LHA::CMixer in the type records of FableWin.pdb and Ego_r.pdb; the class CAudioParamBlock is descriptive.
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?SetSlot@CAudioParamBlock@@QAEXKPAX0@Z.
#define FABLE_RETAIL_CSOUNDPLAYER_CLASS
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_CHANGE_BITS
#define FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CAudioParamBlock.h"
#include "libpk/CSoundSystemOwner.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

void CAudioParamBlock::SetGainSendFader(unsigned int fader, float gain, float time)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (fader < 16) {
        m_gains[fader].SetTarget(gain, 0.0f, time);
        m_soundSystem->EventManager->MarkGainChanged();
        if (m_soundSystem->Player)
            m_soundSystem->Player->UpdateGain();
    }
}
