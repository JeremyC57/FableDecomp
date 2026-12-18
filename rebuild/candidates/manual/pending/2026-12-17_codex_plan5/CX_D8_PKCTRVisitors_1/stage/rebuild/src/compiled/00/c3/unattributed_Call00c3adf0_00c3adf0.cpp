// Leaf: ?ForEach@?$PKCTRList@USDriverIndexNode@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C3ADF0. Slot 10 at 012b54e8 and 012b5578 passes stack visitor 012b5528 to slot 13 of the implementation at +4. CBankProcessor 00c2e0c0 constructs the driver map at +0x0c via 00c3abf0. CBankProcessor.h models its pointer/index pair. SDriverIndexNode follows the adjacent SSampleIndexNode spelling for the driver map.
#include "libpk/PKCTRList.h"
struct SDriverIndexNode;

struct CParam_012b5528 {
    virtual void v00();
    void* m_value;
    CParam_012b5528(void* value) : m_value(value) { }
    ~CParam_012b5528() { }
};

template<> void PKCTRList<SDriverIndexNode>::ForEach(void* visitor)
{
    CParam_012b5528 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
