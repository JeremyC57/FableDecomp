// Leaf: ?Release@CSample@@QAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: libpk stream buffer state. See PROOF.md.
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include <stddef.h>
#include "libpk/CCustomDriver.h"
FABLE_STATIC_ASSERT(offsetof(CSample,m_references)==0x1e);

void CSample::Release()
{
    --m_references;
}
