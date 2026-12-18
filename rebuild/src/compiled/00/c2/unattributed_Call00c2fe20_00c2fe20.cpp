// Leaf: ?ForEach@?$PKCTRList@UCEventRecord@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2FE20. Slot 10 at 012b4a18 and 012b4bd8 passes stack visitor 012b4a68 to slot 13 of the implementation at +4. CBankProcessor.h types the event record list at +0x20. 00c2eed0 calls 00c306d0 to build it. 00c30730 destroys it. Both use 012b4bd8.
#include "libpk/PKCTRList.h"
struct CEventRecord;

struct CParam_012b4a68 {
    virtual void v00();
    void* m_value;
    CParam_012b4a68(void* value) : m_value(value) { }
    ~CParam_012b4a68() { }
};

template<> void PKCTRList<CEventRecord>::ForEach(void* visitor)
{
    CParam_012b4a68 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
