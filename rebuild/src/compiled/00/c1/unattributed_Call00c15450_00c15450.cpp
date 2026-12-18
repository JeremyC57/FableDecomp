// Leaf: ?ForEach@?$PKCTRList@VCEventScript@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C15450. Slot 10 at 012b2888 and 012b29b0 passes stack visitor 012b28d0 to slot 13 of the implementation at +4. PKCDeferredBank 00c14f90 places this registry at +0x10. 00c2cbd0 inserts the script there through slot 9, as CEventScript.h models.
#include "libpk/PKCTRList.h"
class CEventScript;

struct CParam_012b28d0 {
    virtual void v00();
    void* m_value;
    CParam_012b28d0(void* value) : m_value(value) { }
    ~CParam_012b28d0() { }
};

template<> void PKCTRList<CEventScript>::ForEach(void* visitor)
{
    CParam_012b28d0 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
