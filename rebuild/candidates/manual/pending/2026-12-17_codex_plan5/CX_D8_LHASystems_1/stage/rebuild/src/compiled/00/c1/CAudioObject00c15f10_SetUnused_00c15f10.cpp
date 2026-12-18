// Leaf: ?SetGlobalPan@CSoundPlayer@@UAEXM@Z
// Retail 0x00C15F10. one-source:LHA::CMusicSystem::SetGlobalPan, FableWin TPI 70ade and Ego_r 62bb2, slot 5. Slot 5 at 012b2a74 matches the LHA::CMusicSystem declaration. The implementation takes and releases the audio lock without using the pan argument. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern unsigned char g_AudioProfileSection_0143bb14[1];   // 0x0143BB14

class CSoundPlayer {
public:
    virtual void SetGlobalPan(float value);
};

void CSoundPlayer::SetGlobalPan(float)
{
    PKCProtectionInstance lock((PKCCriticalSection*)g_AudioProfileSection_0143bb14);
}