// Leaf: ?ForEach@?$PKCTRList@USSampleIndexNode@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C3B380. Slot 10 at 012b55c0 and 012b5650 passes stack visitor 012b5600 to slot 13 of the implementation at +4. CBankProcessor 00c2e0c0 builds the sample map at +0x3c via 00c3b180. 00c3b0e0 inserts the SSampleIndexNode constructed by 00c3b0c0, as CBankProcessor.h models.
#include "libpk/PKCTRList.h"
struct SSampleIndexNode;

struct CParam_012b5600 {
    virtual void v00();
    void* m_value;
    CParam_012b5600(void* value) : m_value(value) { }
    ~CParam_012b5600() { }
};

template<> void PKCTRList<SSampleIndexNode>::ForEach(void* visitor)
{
    CParam_012b5600 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
