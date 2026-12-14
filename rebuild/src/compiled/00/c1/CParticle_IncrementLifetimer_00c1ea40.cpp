//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1ea40 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
