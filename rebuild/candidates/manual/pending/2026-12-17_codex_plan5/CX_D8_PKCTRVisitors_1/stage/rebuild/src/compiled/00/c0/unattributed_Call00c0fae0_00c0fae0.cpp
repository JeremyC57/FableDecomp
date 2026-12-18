// Leaf: ?ForEach@?$PKCTRList@UCDriverGroup@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C0FAE0. Slot 10 at 012b2308 and 012b23f0 wraps the typed visitor and passes it to implementation slot 13. CScriptHost 00c0edf0 installs this registry at +0x74. FindGroup 00c0e950 queries by number and CreateGroup 00c0e8e0 creates a CDriverGroup through 00c1e6d0.
#include "libpk/PKCTRList.h"
struct CDriverGroup;

struct CParam_012b2438 {
    virtual void v00();
    void* m_value;
    CParam_012b2438(void* value) : m_value(value) { }
    ~CParam_012b2438() { }
};

template<> void PKCTRList<CDriverGroup>::ForEach(void* visitor)
{
    CParam_012b2438 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
