// Leaf: ?ForEach@?$PKCTRList@UCSoundEventEntry@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C24940. Slot 10 at 012b3b58 and 012b3d60 wraps the typed visitor and passes it to implementation slot 13. FindEntry 00c21eb0 gets the first CSoundEventEntry at set +0x228 and compares its +0x1c key against the supplied limit. Constructor 00c222d0 builds the queue.
#include "libpk/PKCTRList.h"
struct CSoundEventEntry;

struct CParam_012b3ba0 {
    virtual void v00();
    void* m_value;
    CParam_012b3ba0(void* value) : m_value(value) { }
    ~CParam_012b3ba0() { }
};

template<> void PKCTRList<CSoundEventEntry>::ForEach(void* visitor)
{
    CParam_012b3ba0 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
