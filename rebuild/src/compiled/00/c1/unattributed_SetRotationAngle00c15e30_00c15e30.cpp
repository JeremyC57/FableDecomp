// Leaf: ?SetGlobalGain@CSoundPlayer@@UAEXM@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C15E30. one-source:LHA::CMusicSystem::SetGlobalGain, FableWin TPI 70ade and Ego_r 62bb2, slot 3. Slot 3 at 012b2a74. Stores the gain at +0x10 under the audio lock, then updates the playing voices through 00c15b90. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;

// Keep the existing out-of-line update binding on this same receiver.
struct CTCGraphicAppearanceSprite_00c15e30 {
    void Update();
};

class CSoundPlayer {
public:
    virtual void SetGlobalGain(float value);
    unsigned char _pad[0xc];
    float Gain;  // +0x10
};

void CSoundPlayer::SetGlobalGain(float value)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    Gain = value;
    reinterpret_cast<CTCGraphicAppearanceSprite_00c15e30*>(this)->Update();
}
