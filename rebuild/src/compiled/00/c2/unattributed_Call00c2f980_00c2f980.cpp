// Leaf: ?ForEach@?$PKCTRList@USSampleHeader@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2F980. Slot 10 at 012b4998 and 012b4b48 passes stack visitor 012b4a58 to slot 13 of the implementation at +4. CBankProcessor.h types the bank at +0 as a sample header list. 00c2eed0 calls its constructor 00c304f0. That constructor and destructor 00c30550 install 012b4b48.
#include "libpk/PKCTRList.h"
struct SSampleHeader;

struct CParam_012b4a58 {
    virtual void v00();
    void* m_value;
    CParam_012b4a58(void* value) : m_value(value) { }
    ~CParam_012b4a58() { }
};

template<> void PKCTRList<SSampleHeader>::ForEach(void* visitor)
{
    CParam_012b4a58 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
