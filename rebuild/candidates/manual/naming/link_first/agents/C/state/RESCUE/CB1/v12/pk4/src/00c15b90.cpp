// CSoundPlayer::UpdateGain() -- under the audio lock: the gain of the send faders goes to both instances
// Leaf: ?UpdateGain@CSoundPlayer@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C15B90, 106 bytes. Built under /EHsc. Callers: SetGlobalGain 0x00C15E30 and the sound system.
// Name: descriptive (libpk has no PDB and no RTTI).
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundPlayer.h"
#include "libpk/CInstanceManager.h"
extern PKCCriticalSection g_lock_0143bb14;                  // 0x0143BB14

void CSoundPlayer::UpdateGain()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    float gain = GetGain();
    Instances->SetScale(gain);
}
