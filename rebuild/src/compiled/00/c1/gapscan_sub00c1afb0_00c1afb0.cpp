// PKCStaticQueue<SFileRequest>::GetCount() -- slot 2: the number of queued items.
// Leaf: ?GetCount@?$PKCStaticQueue@USFileRequest@@@@UAEKXZ
// Class: PKCStaticQueue<SFileRequest> of libpk/PKCStaticQueue.h, table 0x012B2FC8; descriptive (no PDB covers libpk).
#define FABLE_RETAIL_PKCSTATICQUEUE_BODIES
#include "libpk/PKCStaticQueue.h"
struct SFileRequest;

template unsigned long PKCStaticQueue<SFileRequest>::GetCount();
