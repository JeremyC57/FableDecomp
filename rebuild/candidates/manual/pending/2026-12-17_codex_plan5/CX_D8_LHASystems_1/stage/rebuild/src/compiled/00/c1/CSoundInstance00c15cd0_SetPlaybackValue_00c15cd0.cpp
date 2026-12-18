// Leaf: ?Stop@CSoundPlayer@@UAEXI@Z
// Flags: /EHsc
// Retail 0x00C15CD0. one-source:LHA::CMusicSystem::Stop, FableWin TPI 70ade and Ego_r 62bb2, slot 2. Slot 2 at 012b2a74 matches the LHA::CMusicSystem declaration. Fades the voices through CInstanceManager::FadeOutAll at 00c2d210. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;  // 0x0143BB14: the module's critical section


struct CInstanceManager {
    void FadeOutAll(float value);            // 0x00C2D210
};

class CSoundPlayer {
public:
    long m_4;
    CInstanceManager* m_pPlayer;      // +0x08
    virtual void Stop(unsigned int value);
};

void CSoundPlayer::Stop(unsigned int value)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    m_pPlayer->FadeOutAll((float)value);
}