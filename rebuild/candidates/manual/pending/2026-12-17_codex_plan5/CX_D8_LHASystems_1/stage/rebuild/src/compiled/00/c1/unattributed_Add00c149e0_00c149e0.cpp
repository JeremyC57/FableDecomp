// Leaf: ?RemoveMapHandle@PKCDeferredBank@@UAEXI@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C149E0. one-source:LHA::CAtmosSystem::RemoveMapHandle, FableWin TPI 70afa and Ego_r 62bce, slot 6. Slot 6 at 012b29f8. Passes the handle to 00c2a6d0 on the registry at +8 to release the entry. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;

// The bound registry helper takes one opaque word. The public interface names the handle.
struct CTarget_00c149e0 {
    void Add(void*);
};

struct PKCDeferredBank {
    virtual void RemoveMapHandle(unsigned int handle);
    unsigned char _pad[4];
    CTarget_00c149e0* Registry;  // +8
};

void PKCDeferredBank::RemoveMapHandle(unsigned int handle)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    Registry->Add(reinterpret_cast<void*>(handle));
}
