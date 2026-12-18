// Leaf: ?GetAtmosCount@PKCDeferredBank@@UAEIXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C14CA0. one-source:LHA::CAtmosSystem::GetAtmosCount, FableWin TPI 70afa and Ego_r 62bce, slot 15. Slot 15 at 012b29f8 matches the LHA::CAtmosSystem declaration. Reads the list at +0x10 through count slot 15. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14


struct CAtmosList {             // polymorphic member at +0x10
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual unsigned int GetCount();                  // slot 15
};

struct PKCDeferredBank {
    unsigned char _pad[0x0c];
    CAtmosList m_target;         // +0x10
    virtual unsigned int GetAtmosCount();
};

unsigned int PKCDeferredBank::GetAtmosCount()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    return m_target.GetCount();
}