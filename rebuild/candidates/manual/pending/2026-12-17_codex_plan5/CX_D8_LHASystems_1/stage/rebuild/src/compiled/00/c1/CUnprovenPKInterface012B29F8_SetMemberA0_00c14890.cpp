// Leaf: ?SetSFXDampingWeight@PKCDeferredBank@@UAEXM@Z
// Retail 0x00C14890. one-source:LHA::CAtmosSystem::SetSFXDampingWeight, FableWin TPI 70afa and Ego_r 62bce, slot 9. Slot 9 at 012b29f8 matches the LHA::CAtmosSystem declaration. Stores the weight at +0xa0, directly after the distance. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;               // 0x0143BB14
struct PKCDeferredBank {
    virtual void SetSFXDampingWeight(float value);           // slot 9
    unsigned char _body[0x9C];                      // +0x04 .. (not touched here)
    float SFXDampingWeight;                                  // +0xA0
};
void PKCDeferredBank::SetSFXDampingWeight(float value)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    SFXDampingWeight = value;
}