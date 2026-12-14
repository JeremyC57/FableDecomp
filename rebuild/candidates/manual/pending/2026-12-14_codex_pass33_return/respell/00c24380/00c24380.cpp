// Leaf: ?Visit@CParam_012b3aac@@UAEXPAX@Z
// Flags: /O2 /Oy /W3
// Descriptive: slot zero of the visitor passed to the container by 00c24320.
#define FABLE_RETAIL_EVENT_VISITORS_PASS33
#include "libpk/PKCTRList.h"

void CParam_012b3aac::Visit(void* item)
{
    m_value->Visit(*static_cast<CUnprovenListItem_012b3938**>(item));
}
