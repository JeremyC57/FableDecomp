// Leaf: ?ForEach@?$PKCTRList@UCDriver@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C0F6E0. Slot 10 at 012b2288 and 012b2350 passes stack visitor 012b2398 to slot 13 of the implementation at +4. CScriptHost.h types the +0x50 list. Constructor 00c0edf0 installs its table and 00c0eaf0 drains drivers through GetFirst.
#include "libpk/PKCTRList.h"
struct CDriver;

struct CParam_012b2398 {
    virtual void v00();
    void* m_value;
    CParam_012b2398(void* value) : m_value(value) { }
    ~CParam_012b2398() { }
};

template<> void PKCTRList<CDriver>::ForEach(void* visitor)
{
    CParam_012b2398 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
