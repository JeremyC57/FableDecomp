// Leaf: ?SetDiskByteGranularity@CSoundPlayer@@UAEXI@Z
// Retail 0x00C15FC0. one-source:LHA::CMusicSystem::SetDiskByteGranularity, FableWin TPI 70ade and Ego_r 62bb2, slot 10. Slot 10 at 012b2a74 matches the LHA::CMusicSystem declaration. Updates the first word of the record at +8. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;              // 0x0143BB14
class CSoundPlayer {
public:
    unsigned char _pad[4];
    unsigned int* Granularity;                         // +0x08
    virtual void SetDiskByteGranularity(unsigned int value);
};
void CSoundPlayer::SetDiskByteGranularity(unsigned int value)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    *Granularity = value;
}
