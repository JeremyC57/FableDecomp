// Leaf: ?ForEach@?$PKCTRList@VCScriptHost@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C0A3B0. Slot 10 at 012b1c00 and 012b1c98 wraps the typed visitor and passes it to implementation slot 13. CSoundSystem 00c094a0 installs the registry at +4. The bank constructor 00c0edf0 adds this CScriptHost to its owner at +4 through slot 9.
#include "libpk/PKCTRList.h"
class CScriptHost;

struct CParam_012b1d44 {
    virtual void v00();
    void* m_value;
    CParam_012b1d44(void* value) : m_value(value) { }
    ~CParam_012b1d44() { }
};

template<> void PKCTRList<CScriptHost>::ForEach(void* visitor)
{
    CParam_012b1d44 parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
