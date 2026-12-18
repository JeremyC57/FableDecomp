// Leaf: ?ForEach@?$PKCTRList@UCGridCursor@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2B180. Slot 10 of 012b4210, 012b4340 and 012b4460. Constructor 00c2a8c0 installs the list at +8. SendState 00c2a7a0 dispatches through +8 with 012b4178. Its adapter 00c2a470 takes CGridCursor* and binds CGridCursor::Update at 00c371c0. CGridCursor.h gives the struct type and float key at +4.
#include "libpk/PKCTRList.h"
struct CGridCursor;

struct CParam_012b4260 {
    virtual void v00();
    void* m_value;
    CParam_012b4260(void* value) : m_value(value) { }
    ~CParam_012b4260() { }
};

template<> void PKCTRList<CGridCursor>::ForEach(void* visitor)
{
    CParam_012b4260 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
