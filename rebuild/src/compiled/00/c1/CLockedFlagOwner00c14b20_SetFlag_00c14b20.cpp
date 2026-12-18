// Leaf: ?UpdateMaps@PKCDeferredBank@@UAEXXZ
// Retail 0x00C14B20. one-source:LHA::CAtmosSystem::UpdateMaps, FableWin TPI 70afa and Ego_r 62bce, slot 0. Slot 0 at 012b29f8 matches the LHA::CAtmosSystem declaration. Marks the registry at +8 dirty through its +4 byte. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;         // 0x0143BB14


struct CMapRegistryState {
    unsigned char _pad[4];
    bool          Dirty;                          // +0x04
};

struct PKCDeferredBank {
    unsigned char          _pad[4];
    CMapRegistryState*  m_pHolder;              // +0x08
    virtual void UpdateMaps();
};

void PKCDeferredBank::UpdateMaps()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    m_pHolder->Dirty = true;
}