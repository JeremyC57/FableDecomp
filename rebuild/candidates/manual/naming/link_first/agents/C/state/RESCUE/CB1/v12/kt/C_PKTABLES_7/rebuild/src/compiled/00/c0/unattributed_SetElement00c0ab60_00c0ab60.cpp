// CAudioParamBlock::SetPitchSendFader(unsigned int fader, float pitch) -- under the audio lock: the pitch factor of a fader below 8; when it changes, the event manager and the music player take the new pitches
// Leaf: ?SetPitchSendFader@CAudioParamBlock@@UAEXIM@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0AB60, 157 bytes. Slot 5 of the class table 0x012B1E84.
// Name: slot 5 of LHA::CMixer in the type records of FableWin.pdb and Ego_r.pdb; the class CAudioParamBlock is descriptive.
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?SetElement@CCombatAbilityDef_00c0ab60@@QAEXKM@Z.
#define FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CAudioParamBlock.h"
#include "libpk/CSoundPlayer.h"
extern PKCCriticalSection g_lock_0143bb14;                  // 0x0143BB14

struct CLockedFlagOwner_00c111c0 { void SetFlagBit0(); };           // 0x00C111C0
struct CSoundSystem {
    unsigned char _pad[0x38];
    CLockedFlagOwner_00c111c0* m_pDisplay;                         // +0x38 the event manager
    unsigned char _pad2[0x24];
    CSoundPlayer* Player;                                          // +0x60
};

void CAudioParamBlock::SetPitchSendFader(unsigned int fader, float pitch)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    if (fader < 8 && m_pitchFactors[fader] != pitch) {
        m_pitchFactors[fader] = pitch;
        m_soundSystem->m_pDisplay->SetFlagBit0();
        if (m_soundSystem->Player)
            m_soundSystem->Player->UpdatePitch();
    }
}
