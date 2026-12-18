// Leaf: ?SetMapSFXRangeOverrides@PKCDeferredBank@@UAEX_N@Z
// Retail 0x00C14930. one-source:LHA::CAtmosSystem::SetMapSFXRangeOverrides, FableWin TPI 70afa and Ego_r 62bce, slot 3. Slot 3 at 012b29f8 matches the LHA::CAtmosSystem declaration. Updates the range override flag at registry +0xce, following the mute and freeze flags. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern unsigned char g_AtmosProfileSection_0143bb14[1];   // 0x0143BB14

struct CMapRegistryState {
    unsigned char _pad[0xce];
    bool MapSFXRangeOverrides;                                      // +0xce
};

struct PKCDeferredBank {
    unsigned char       _pad[4];
    CMapRegistryState*    m_pAtmos;                  // +0x08
    virtual void SetMapSFXRangeOverrides(bool mode);
};

void PKCDeferredBank::SetMapSFXRangeOverrides(bool mode)
{
    PKCProtectionInstance lock((PKCCriticalSection*)g_AtmosProfileSection_0143bb14);
    m_pAtmos->MapSFXRangeOverrides = mode;
}