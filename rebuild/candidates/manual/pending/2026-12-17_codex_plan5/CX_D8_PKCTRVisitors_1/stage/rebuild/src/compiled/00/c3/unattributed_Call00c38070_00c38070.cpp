// Leaf: ?ForEach@?$PKCTRList@VCAmbientSource@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C38070. Slot 10 at 012b5298 and 012b52e0 wraps the typed visitor and passes it to implementation slot 13. Emitter constructor 00c37c90 installs 012b5328 at +0x28. CreateEntry 00c37990 creates the 0x68-byte object at 00c47340 and registers it here. The constructor starts CAmbientSource::CreateTriggers at 00c47050.
#include "libpk/PKCTRList.h"
class CAmbientSource;

struct CParam_012b52d8 {
    virtual void v00();
    void* m_value;
    CParam_012b52d8(void* value) : m_value(value) { }
    ~CParam_012b52d8() { }
};

template<> void PKCTRList<CAmbientSource>::ForEach(void* visitor)
{
    CParam_012b52d8 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
