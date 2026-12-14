// Leaf: ?Visit@CParam_012b3ab4@@UAEXPAX@Z
// Flags: /O2 /Oy /W3
// Descriptive: slot zero of the visitor passed to the container by 00c243d0.
#define FABLE_RETAIL_EVENT_VISITORS_PASS33
#include "libpk/PKCTRList.h"

void CParam_012b3ab4::Visit(void* item)
{
    m_value->Visit(*static_cast<CUnprovenListItem_012b3978**>(item));
}
