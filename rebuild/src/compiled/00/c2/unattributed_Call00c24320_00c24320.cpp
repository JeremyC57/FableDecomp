// Leaf: ?ForEach@?$PKCTRList@VCPooledResource@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C24320. Slot 10 at 012b3938 and 012b3ec8 passes stack visitor 012b3aac to slot 13 of the implementation at +4. CSoundEventSet constructs this list at 00c222d0. Activate 00c26560 inserts a CPooledResource, indexed by GetIndexSlot 00c26740.
#include "libpk/PKCTRList.h"
class CPooledResource;

struct CParam_012b3aac {
    virtual void v00();
    void* m_value;
    CParam_012b3aac(void* value) : m_value(value) { }
    ~CParam_012b3aac() { }
};

template<> void PKCTRList<CPooledResource>::ForEach(void* visitor)
{
    CParam_012b3aac parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
