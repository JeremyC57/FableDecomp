// Leaf: ?ForEach@?$PKCTRList@UCLoadMessage@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C30BE0. Slot 10 at 012b4c30 and 012b4cc0 passes stack visitor 012b4c70 to slot 13 of the implementation at +4. 00c308f0 builds the log with validity at +0x30. 00c307e0 inserts the message with string at +4 and serial at +8, and 00c30940 destroys its string. CScriptHost.h types CLoadLog.
#include "libpk/PKCTRList.h"
struct CLoadMessage;

struct CParam_012b4c70 {
    virtual void v00();
    void* m_value;
    CParam_012b4c70(void* value) : m_value(value) { }
    ~CParam_012b4c70() { }
};

template<> void PKCTRList<CLoadMessage>::ForEach(void* visitor)
{
    CParam_012b4c70 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
