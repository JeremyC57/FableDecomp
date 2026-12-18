// Leaf: ?SetSFXDampingDistance@PKCDeferredBank@@UAEXM@Z
// Retail 0x00C14860. one-source:LHA::CAtmosSystem::SetSFXDampingDistance, FableWin TPI 70afa and Ego_r 62bce, slot 8. Slot 8 at 012b29f8 matches the LHA::CAtmosSystem declaration. Stores the distance at +0x9c, the first damping field. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;               // 0x0143BB14
struct PKCDeferredBank {
    virtual void SetSFXDampingDistance(float value);           // slot 8
    unsigned char _body[0x98];                      // +0x04 .. (not touched here)
    float SFXDampingDistance;                                  // +0x9C
};
void PKCDeferredBank::SetSFXDampingDistance(float value)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    SFXDampingDistance = value;
}