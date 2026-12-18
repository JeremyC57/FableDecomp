// Leaf: ?GetAtmos@PKCDeferredBank@@UAEPAVCAtmos@LHA@@I@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C14D00. one-source:LHA::CAtmosSystem::GetAtmos, FableWin TPI 70afa and Ego_r 62bce, slot 16. Slot 16 at 012b29f8 matches the LHA::CAtmosSystem declaration. Calls the indexed retrieval slot 13 of the same list at +0x10. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive.
namespace LHA { class CAtmos; }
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
    virtual LHA::CAtmos* GetItemByIndex(unsigned int value);       // slot 13
};

struct PKCDeferredBank {
    unsigned char _pad[0x0c];
    CAtmosList m_target;         // +0x10
    virtual LHA::CAtmos* GetAtmos(unsigned int value);
};

LHA::CAtmos* PKCDeferredBank::GetAtmos(unsigned int value)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    return m_target.GetItemByIndex(value);
}