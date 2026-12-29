// Leaf: ?SetDiskBackBufferCount@CSoundPlayer@@UAEXI@Z
// Retail 0x00C16020. one-source:LHA::CMusicSystem::SetDiskBackBufferCount, FableWin TPI 70ade and Ego_r 62bb2, slot 12. Slot 12 at 012b2a74 matches the LHA::CMusicSystem declaration. Writes the back buffer count at record +4. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;               // 0x0143BB14
struct SMusicBufferSettings {
    unsigned int DiskByteGranularity;                                         // +0x00
    unsigned int DiskBackBufferCount;                                         // +0x04
    unsigned int DiskFrontBufferCount;                                         // +0x08
    unsigned int OutputPCMBufferCount;                                         // +0x0C
    unsigned int OutputPCMBufferSampleSize;                                         // +0x10
    unsigned int OutputPCMPreloadBufferCount;                                         // +0x14
};
class CSoundPlayer {
public:
    virtual void SetDiskBackBufferCount(unsigned int value);           // slot 12
    long Field04;                                        // +0x04 (not touched here)
    SMusicBufferSettings* Record;                    // +0x08
};
void CSoundPlayer::SetDiskBackBufferCount(unsigned int value)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    Record->DiskBackBufferCount = value;
}
