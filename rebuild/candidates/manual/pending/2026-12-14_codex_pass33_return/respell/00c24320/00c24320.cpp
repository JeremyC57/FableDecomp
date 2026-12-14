// Leaf: ?ForEach@?$PKCTRList@VCUnprovenListItem_012b3938@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: PKCTRList slot 10. The container receives the adapter for 012b3aac.
#define FABLE_RETAIL_EVENT_VISITORS_PASS33
#include "libpk/PKCTRList.h"

template<> void PKCTRList<CUnprovenListItem_012b3938>::ForEach(void* visitor)
{
    CParam_012b3aac adapter(visitor);
    m_pImpl->ForEach(&adapter);
}
