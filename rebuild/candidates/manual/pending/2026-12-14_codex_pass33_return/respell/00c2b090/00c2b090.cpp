// Leaf: ?Visit@CParam_012b4250@@UAEXPAX@Z
// Flags: /O2 /Oy /W3
// Descriptive: slot zero of the visitor passed to the container by 00c2b030.
#define FABLE_RETAIL_AMBIENT_VISITORS_PASS33
#include "libpk/PKCTRList.h"

void CParam_012b4250::Visit(void* item)
{
    m_value->Visit(*static_cast<CUnprovenListItem_012b4190**>(item));
}
