// Leaf: ?ForEach@?$PKCTRList@USDriverRecord@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2FBD0. Slot 10 at 012b49d8 and 012b4b90 passes stack visitor 012b4a60 to slot 13 of the implementation at +4. CBankProcessor.h types the driver record list at +0x10. 00c2eed0 constructs it through 00c305e0. The constructor and destructor 00c30640 install 012b4b90.
#include "libpk/PKCTRList.h"
struct SDriverRecord;

struct CParam_012b4a60 {
    virtual void v00();
    void* m_value;
    CParam_012b4a60(void* value) : m_value(value) { }
    ~CParam_012b4a60() { }
};

template<> void PKCTRList<SDriverRecord>::ForEach(void* visitor)
{
    CParam_012b4a60 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
