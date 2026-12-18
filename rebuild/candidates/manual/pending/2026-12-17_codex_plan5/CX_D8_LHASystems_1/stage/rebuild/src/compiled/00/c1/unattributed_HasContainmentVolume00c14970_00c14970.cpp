// Leaf: ?IsMapHandleActive@PKCDeferredBank@@UAE_NI@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C14970. one-source:LHA::CAtmosSystem::IsMapHandleActive, FableWin TPI 70afa and Ego_r 62bce, slot 5. Slot 5 at 012b29f8. Passes the handle to 00c2a320 on the map registry at +8 and returns its boolean result. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;

// The bound registry helper takes one opaque word. The public interface names the handle.
struct CTarget_00c14970 {
    bool Has(void*);
};

struct PKCDeferredBank {
    virtual bool IsMapHandleActive(unsigned int handle);
    unsigned char _pad[4];
    CTarget_00c14970* Registry;  // +8
};

bool PKCDeferredBank::IsMapHandleActive(unsigned int handle)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    return Registry->Has(reinterpret_cast<void*>(handle));
}
