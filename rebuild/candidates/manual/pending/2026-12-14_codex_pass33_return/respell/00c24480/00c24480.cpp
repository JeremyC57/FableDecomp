// Leaf: ?ForEach@?$PKCTRList@VCUnprovenListItem_012b39b8@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: PKCTRList slot 10. The container receives the adapter for 012b3abc.
#define FABLE_RETAIL_EVENT_VISITORS_PASS33
#include "libpk/PKCTRList.h"

template<> void PKCTRList<CUnprovenListItem_012b39b8>::ForEach(void* visitor)
{
    CParam_012b3abc adapter(visitor);
    m_pImpl->ForEach(&adapter);
}
