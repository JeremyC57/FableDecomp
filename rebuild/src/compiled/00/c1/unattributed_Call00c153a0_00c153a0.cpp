// Leaf: ?ForEach@?$PKCTRList@UCEvent@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C153A0. Slot 10 at 012b2848 and 012b4670 passes stack visitor 012b28c8 to slot 13 of the implementation at +4. CEventScript.h types the +8 event container. 00c2cbd0 builds it, 00c2d030 destroys it and 00c2cd90 is its typed base destructor.
#include "libpk/PKCTRList.h"
struct CEvent;

struct CParam_012b28c8 {
    virtual void v00();
    void* m_value;
    CParam_012b28c8(void* value) : m_value(value) { }
    ~CParam_012b28c8() { }
};

template<> void PKCTRList<CEvent>::ForEach(void* visitor)
{
    CParam_012b28c8 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
