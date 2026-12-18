// Leaf: ?ForEach@?$PKCTRList@UCSoundResource@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2B030. Slot 10 at 012b4190 and 012b7ce8 passes stack visitor 012b4250 to slot 13 of the implementation at +4. CAmbientEmitter 00c44eb0 installs the table at +0x50. AcquireSounds 00c44ce0 adds CSoundResource pointers from the bank.
#include "libpk/PKCTRList.h"
struct CSoundResource;

struct CParam_012b4250 {
    virtual void v00();
    void* m_value;
    CParam_012b4250(void* value) : m_value(value) { }
    ~CParam_012b4250() { }
};

template<> void PKCTRList<CSoundResource>::ForEach(void* visitor)
{
    CParam_012b4250 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
