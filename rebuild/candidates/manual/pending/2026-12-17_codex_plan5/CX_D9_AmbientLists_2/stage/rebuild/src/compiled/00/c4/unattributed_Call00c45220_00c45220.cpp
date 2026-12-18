// Leaf: ?ForEach@?$PKCTRList@VCAmbientEvent@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C45220. Slot 10 at 012b7ca0 wraps the visitor in a stack adapter and calls implementation slot 13, the ForEach pair in libpk/PKCTRList.h. 00c44eb0 builds this list at emitter +0x20 via 00c45660. 00c44ce0 models pending CAmbientEvent records here.
#include "libpk/PKCTRList.h"
class CAmbientEvent;

struct CParam_012b7c08 {
    virtual void v00();
    void* m_value;
    CParam_012b7c08(void* value) : m_value(value) { }
    ~CParam_012b7c08() { }
};

template<> void PKCTRList<CAmbientEvent>::ForEach(void* visitor)
{
    CParam_012b7c08 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
