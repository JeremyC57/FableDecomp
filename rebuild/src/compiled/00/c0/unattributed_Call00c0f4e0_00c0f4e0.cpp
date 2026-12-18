// Leaf: ?ForEach@?$PKCTRList@UCBufferedSample@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C0F4E0. List slot 10 passes stack visitor 012b2348 to implementation slot 13. CBufferedSample constructor 00c1e110 inserts this into host +0x38 at slot 9. Host constructor 00c0edf0 sets table 012b2560 there. Comparator 00c0fc90 reads the same key at +0x28.
#include "libpk/PKCTRList.h"
struct CBufferedSample;

struct CParam_012b2348 {
    virtual void v00();
    void* m_value;
    CParam_012b2348(void* value) : m_value(value) { }
    ~CParam_012b2348() { }
};

template<> void PKCTRList<CBufferedSample>::ForEach(void* visitor)
{
    CParam_012b2348 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
