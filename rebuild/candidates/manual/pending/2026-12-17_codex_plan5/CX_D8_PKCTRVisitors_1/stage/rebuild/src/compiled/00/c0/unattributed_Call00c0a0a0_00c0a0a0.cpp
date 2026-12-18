// Leaf: ?ForEach@?$PKCTRList@UCListItem@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C0A0A0. Slot 10 at 012b1bc0 and 012b1b78 passes stack visitor 012b1c88 to slot 13 of the implementation at +4. RunAllItems 00c10400 creates the list with this typed prefix. Its first comparator at 00c09d20 compares CListItem keys through the secondary getter.
#include "libpk/PKCTRList.h"
struct CListItem;

struct CParam_012b1c88 {
    virtual void v00();
    void* m_value;
    CParam_012b1c88(void* value) : m_value(value) { }
    ~CParam_012b1c88() { }
};

template<> void PKCTRList<CListItem>::ForEach(void* visitor)
{
    CParam_012b1c88 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
