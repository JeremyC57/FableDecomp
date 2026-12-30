// Leaf: ?SetGlobalPitch@CSoundPlayer@@UAEXM@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C15EA0. one-source:LHA::CMusicSystem::SetGlobalPitch, FableWin TPI 70ade and Ego_r 62bb2, slot 4. Slot 4 at 012b2a74. Stores the pitch at +0x14 under the same lock, then calls 00c15c00. That function binds the pitch computation at 00c0b130. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundPlayer.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundPlayer::SetGlobalPitch(float pitch)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    Pitch = pitch;
    UpdatePitch();
}
