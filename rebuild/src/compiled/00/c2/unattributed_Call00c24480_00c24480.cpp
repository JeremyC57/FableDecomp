// Leaf: ?ForEach@?$PKCTRList@UCSoundEvent@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C24480. Slot 10 at 012b3ac8 and 012b3cd0 wraps the typed visitor and passes it to implementation slot 13. CSoundEventSet 00c222d0 uses this list for three event queues. Initialise 00c21c20 adds the event to +0x198. Slot 1 orders the Priority at event +0x14.
#include "libpk/PKCTRList.h"
struct CSoundEvent;

struct CParam_012b3abc {
    virtual void v00();
    void* m_value;
    CParam_012b3abc(void* value) : m_value(value) { }
    ~CParam_012b3abc() { }
};

template<> void PKCTRList<CSoundEvent>::ForEach(void* visitor)
{
    CParam_012b3abc parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
