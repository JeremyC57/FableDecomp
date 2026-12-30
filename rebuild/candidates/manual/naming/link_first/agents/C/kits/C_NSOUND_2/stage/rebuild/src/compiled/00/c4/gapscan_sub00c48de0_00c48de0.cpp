// PKCStaticQueue<SDecoderMessage>::GetCount() -- slot 2: the number of queued items.
// Leaf: ?GetCount@?$PKCStaticQueue@USDecoderMessage@@@@UAEKXZ
// Class: PKCStaticQueue<SDecoderMessage> of libpk/PKCStaticQueue.h, table 0x012B8024; descriptive (no PDB covers libpk).
#define FABLE_RETAIL_PKCSTATICQUEUE_BODIES
#include "libpk/PKCStaticQueue.h"
struct SDecoderMessage;

template unsigned long PKCStaticQueue<SDecoderMessage>::GetCount();
