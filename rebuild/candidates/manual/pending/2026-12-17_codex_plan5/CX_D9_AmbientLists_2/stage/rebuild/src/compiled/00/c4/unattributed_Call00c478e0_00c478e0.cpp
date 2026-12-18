// Leaf: ?ForEach@?$PKCTRList@VCAmbientChannel@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C478E0. Slot 10 at 012b7fd0 wraps the visitor in a stack adapter and calls implementation slot 13, the ForEach pair in libpk/PKCTRList.h. 00c47340 creates this list at source +0x38. 00c470e0 adds CAmbientChannel records here.
#include "libpk/PKCTRList.h"
class CAmbientChannel;

struct CParam_012b7ef0 {
    virtual void v00();
    void* m_value;
    CParam_012b7ef0(void* value) : m_value(value) { }
    ~CParam_012b7ef0() { }
};

template<> void PKCTRList<CAmbientChannel>::ForEach(void* visitor)
{
    CParam_012b7ef0 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
