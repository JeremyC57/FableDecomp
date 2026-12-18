// Leaf: ?ForEach@?$PKCTRList@UCResourceEntry@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2B0D0. Slot 10 at 012b41d0 and 012b51f0 passes stack visitor 012b4258 to slot 13 of the implementation at +4. CResourceMap 00c372c0 owns this list at +0x10. Entry construction 00c364a0 registers the entry, and ReleaseEntry 00c2a5c0 checks the surviving count.
#include "libpk/PKCTRList.h"
struct CResourceEntry;

struct CParam_012b4258 {
    virtual void v00();
    void* m_value;
    CParam_012b4258(void* value) : m_value(value) { }
    ~CParam_012b4258() { }
};

template<> void PKCTRList<CResourceEntry>::ForEach(void* visitor)
{
    CParam_012b4258 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
