// CSoundPlayer::SetGlobalGain(float gain) -- under the audio lock: keep the gain and pass it on to the instances
// Leaf: ?SetGlobalGain@CSoundPlayer@@UAEXM@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C15E30. Built under /EHsc. Slot 3 of the class table 0x012B2A74.
// Name: slot 3 of LHA::CMusicSystem in the type record of FableWin.pdb and Ego_r.pdb; the class CSoundPlayer is descriptive.
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundPlayer.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

void CSoundPlayer::SetGlobalGain(float gain)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    Gain = gain;
    UpdateGain();
}
