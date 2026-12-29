// CSoundPlayer::UpdatePitch() -- under the audio lock: the pitch of the music through its send faders; the result is not used
// Leaf: ?UpdatePitch@CSoundPlayer@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C15C00, 106 bytes. Caller: CAudioParamBlock::SetPitchSendFader 0x00C0AB60.
// Callee: CAudioParamBlock::GetPitch 0x00C0B130, the pitch times the faders that the mask selects.
// Name: descriptive (libpk has no PDB and no RTTI), after its sibling UpdateGain 0x00C15B90.
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?Update@CTCGraphicAppearanceSprite_00c15c00@@QAEXXZ.
#define FABLE_RETAIL_CSOUNDPLAYER_CLASS
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

void CSoundPlayer::UpdatePitch()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    System->Params->GetPitch(Pitch, PitchSendFaders);
}
