// Leaf: ?SetGlobalPitch@CSoundPlayer@@UAEXM@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C15EA0. one-source:LHA::CMusicSystem::SetGlobalPitch, FableWin TPI 70ade and Ego_r 62bb2, slot 4. Slot 4 at 012b2a74. Stores the pitch at +0x14 under the same lock, then calls 00c15c00. That function binds the pitch computation at 00c0b130. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;

// Keep the existing out-of-line update binding on this same receiver.
struct CTCGraphicAppearanceSprite_00c15ea0 {
    void Update();
};

class CSoundPlayer {
public:
    virtual void SetGlobalPitch(float value);
    unsigned char _pad[0x10];
    float Pitch;  // +0x14
};

void CSoundPlayer::SetGlobalPitch(float value)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    Pitch = value;
    reinterpret_cast<CTCGraphicAppearanceSprite_00c15ea0*>(this)->Update();
}
