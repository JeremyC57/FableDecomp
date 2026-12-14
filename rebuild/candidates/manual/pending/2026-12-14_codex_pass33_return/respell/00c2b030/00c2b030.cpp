// Leaf: ?ForEach@?$PKCTRList@VCUnprovenListItem_012b4190@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: PKCTRList slot 10 on the 012b7ce8 list. See LIST_SLOTS.tsv for the table and item family.
#define FABLE_RETAIL_AMBIENT_VISITORS_PASS33
#include "libpk/PKCTRList.h"

template<> void PKCTRList<CUnprovenListItem_012b4190>::ForEach(void* visitor)
{
    CParam_012b4250 adapter(visitor);
    m_pImpl->ForEach(&adapter);
}
