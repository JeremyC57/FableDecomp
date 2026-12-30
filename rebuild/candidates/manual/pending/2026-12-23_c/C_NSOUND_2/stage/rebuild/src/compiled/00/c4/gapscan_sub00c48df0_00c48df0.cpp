// PKCStaticQueue<SDecoderMessage>::IsFull() -- slot 3: has the count reached the capacity?
// Leaf: ?IsFull@?$PKCStaticQueue@USDecoderMessage@@@@UAEJXZ
// Class: PKCStaticQueue<SDecoderMessage> of libpk/PKCStaticQueue.h, table 0x012B8024; descriptive (no PDB covers libpk).
#define FABLE_RETAIL_PKCSTATICQUEUE_BODIES
#include "libpk/PKCStaticQueue.h"
struct SDecoderMessage;

template long PKCStaticQueue<SDecoderMessage>::IsFull();
