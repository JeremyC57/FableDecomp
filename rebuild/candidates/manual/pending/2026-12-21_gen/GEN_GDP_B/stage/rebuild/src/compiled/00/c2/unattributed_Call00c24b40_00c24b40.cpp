// Leaf: ?ForEach@?$PKCTRList@UCStreamBuffer@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C24B40. Slot 10 at 012b3a38 and 012b38f0 passes stack visitor 012b3bf0 to slot 13 of the implementation at +4. CStreamBuffer::Attach 00c262e0 adds the buffer to CSoundEventSet::LoadingBuffers at +0x2e8. ApplyFilter 00c22260 visits this list through slot 10.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CStreamBuffer;

template<> void PKCTRList<CStreamBuffer>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CStreamBuffer> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
