// CSoundPlayer::GetGain() -- the music's gain times the platform's 2D gain, through the send faders of the music
// Leaf: ?GetGain@CSoundPlayer@@QAEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C15A70, 35 bytes. Callers: UpdateGain 0x00C15B90 and the constructor 0x00C16050.
// Callee: CAudioParamBlock::GetGain 0x00C0B420, which multiplies by the faders that the mask selects and clamps to 0..1.
// Name: descriptive (libpk has no PDB and no RTTI).
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?ApplyScaledOwnerValue@CUnattributed_00c15a70@@QAEXXZ.
#define FABLE_RETAIL_CSOUNDPLAYER_CLASS
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#define FABLE_RETAIL_AMBIENT_GAIN_PASS33
#include "libpk/CSoundSystem.h"

float CSoundPlayer::GetGain()
{
    return System->Params->GetGain(Gain * System->EventManager->Gain, GainSendFaders);
}
