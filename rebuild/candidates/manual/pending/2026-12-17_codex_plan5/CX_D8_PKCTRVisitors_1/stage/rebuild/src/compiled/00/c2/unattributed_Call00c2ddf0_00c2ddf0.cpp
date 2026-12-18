// Leaf: ?ForEach@?$PKCTRList@UCSegment@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2DDF0. Slot 10 at 012b4740 and 012b47d0 passes stack visitor 012b4780 to slot 13 of the implementation at +4. CSegmentFile.h models the concrete list constructed by 00c2dfe0. Deleting destructor 00c2dfc0 calls the CSegment specialization at 00c2dde0.
#include "libpk/PKCTRList.h"
struct CSegment;

struct CParam_012b4780 {
    virtual void v00();
    void* m_value;
    CParam_012b4780(void* value) : m_value(value) { }
    ~CParam_012b4780() { }
};

template<> void PKCTRList<CSegment>::ForEach(void* visitor)
{
    CParam_012b4780 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
