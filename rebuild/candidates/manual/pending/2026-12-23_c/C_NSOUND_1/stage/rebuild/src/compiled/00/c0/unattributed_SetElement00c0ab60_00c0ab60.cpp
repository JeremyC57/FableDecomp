// CAudioParamBlock::SetPitchSendFader(unsigned int fader, float pitch) -- under the audio lock: the pitch factor of a fader below 8; when it changes, the event manager and the music player take the new pitches
// Leaf: ?SetPitchSendFader@CAudioParamBlock@@UAEXIM@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0AB60, 157 bytes. Slot 5 of the class table 0x012B1E84.
// Name: slot 5 of LHA::CMixer in the type records of FableWin.pdb and Ego_r.pdb; the class CAudioParamBlock is descriptive.
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?SetElement@CCombatAbilityDef_00c0ab60@@QAEXKM@Z.
#define FABLE_RETAIL_CSOUNDPLAYER_CLASS
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_CHANGE_BITS
#define FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CAudioParamBlock.h"
#include "libpk/CSoundSystemOwner.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

void CAudioParamBlock::SetPitchSendFader(unsigned int fader, float pitch)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (fader < 8 && m_pitchFactors[fader] != pitch) {
        m_pitchFactors[fader] = pitch;
        m_soundSystem->EventManager->MarkPitchChanged();
        if (m_soundSystem->Player)
            m_soundSystem->Player->UpdatePitch();
    }
}
