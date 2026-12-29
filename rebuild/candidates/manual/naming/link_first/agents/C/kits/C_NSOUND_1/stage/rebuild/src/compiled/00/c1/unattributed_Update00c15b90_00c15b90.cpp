// CSoundPlayer::UpdateGain() -- under the audio lock: the gain of the send faders goes to both instances
// Leaf: ?UpdateGain@CSoundPlayer@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C15B90, 106 bytes. Built under /EHsc. Callers: SetGlobalGain 0x00C15E30 and the sound system.
// Name: descriptive (libpk has no PDB and no RTTI).
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?Update@CTCGraphicAppearanceSprite_00c15b90@@QAEXXZ.
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundPlayer.h"
#include "libpk/CInstanceManager.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

void CSoundPlayer::UpdateGain()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    float gain = GetGain();
    Instances->SetScale(gain);
}
