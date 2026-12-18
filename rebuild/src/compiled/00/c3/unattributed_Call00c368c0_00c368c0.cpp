// Leaf: ?ForEach@?$PKCTRList@VCAmbientEmitter@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C368C0. Slot 10 at 012b50f0 and 012b5138 wraps the typed visitor and passes it to implementation slot 13. Resource entry constructor 00c364a0 installs 012b5180 at +0x14. Its destructor 00c36590 releases the entries through FreeAllocation 00c36290, which queries this list and deletes a CAmbientEmitter.
#include "libpk/PKCTRList.h"
class CAmbientEmitter;

struct CParam_012b5130 {
    virtual void v00();
    void* m_value;
    CParam_012b5130(void* value) : m_value(value) { }
    ~CParam_012b5130() { }
};

template<> void PKCTRList<CAmbientEmitter>::ForEach(void* visitor)
{
    CParam_012b5130 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
