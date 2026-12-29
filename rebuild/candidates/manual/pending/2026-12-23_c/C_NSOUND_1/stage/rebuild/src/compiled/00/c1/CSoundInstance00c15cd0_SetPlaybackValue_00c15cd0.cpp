// Leaf: ?Stop@CSoundPlayer@@UAEXI@Z
// Flags: /EHsc
// Retail 0x00C15CD0. one-source:LHA::CMusicSystem::Stop, FableWin TPI 70ade and Ego_r 62bb2, slot 2. Slot 2 at 012b2a74 matches the LHA::CMusicSystem declaration. Fades the voices through CInstanceManager::FadeOutAll at 00c2d210.
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundPlayer.h"
#include "libpk/CInstanceManager.h"
extern PKCCriticalSection g_soundSystemLock;  // 0x0143BB14: the module's critical section

void CSoundPlayer::Stop(unsigned int fadeOutMS)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    Instances->FadeOutAll((float)fadeOutMS);
}
