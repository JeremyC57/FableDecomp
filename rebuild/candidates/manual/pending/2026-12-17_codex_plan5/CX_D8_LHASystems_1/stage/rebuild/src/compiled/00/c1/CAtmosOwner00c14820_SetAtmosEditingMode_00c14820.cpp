// Leaf: ?SetMapBlendTime@PKCDeferredBank@@UAEXM@Z
// Retail 0x00C14820. one-source:LHA::CAtmosSystem::SetMapBlendTime, FableWin TPI 70afa and Ego_r 62bce, slot 7. Slot 7 at 012b29f8 matches the LHA::CAtmosSystem declaration. Sets the registry blend time at +0xc8. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern unsigned char g_AtmosProfileSection_0143bb14[1];   // 0x0143BB14

struct CMapRegistryState {
    unsigned char _pad[0xc8];
    float MapBlendTime;                                      // +0xc8
};

struct PKCDeferredBank {
    unsigned char       _pad[4];
    CMapRegistryState*    m_pAtmos;                  // +0x08
    virtual void SetMapBlendTime(float mode);
};

void PKCDeferredBank::SetMapBlendTime(float mode)
{
    PKCProtectionInstance lock((PKCCriticalSection*)g_AtmosProfileSection_0143bb14);
    m_pAtmos->MapBlendTime = mode;
}