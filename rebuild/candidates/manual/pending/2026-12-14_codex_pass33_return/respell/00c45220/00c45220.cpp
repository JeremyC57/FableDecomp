// Leaf: ?ForEach@?$PKCTRList@VCUnprovenListItem_012b7bc8@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: PKCTRList slot 10 on the 012b7ca0 list. See LIST_SLOTS.tsv for the table and item family.
#define FABLE_RETAIL_AMBIENT_VISITORS_PASS33
#include "libpk/PKCTRList.h"

template<> void PKCTRList<CUnprovenListItem_012b7bc8>::ForEach(void* visitor)
{
    CParam_012b7c08 adapter(visitor);
    m_pImpl->ForEach(&adapter);
}
