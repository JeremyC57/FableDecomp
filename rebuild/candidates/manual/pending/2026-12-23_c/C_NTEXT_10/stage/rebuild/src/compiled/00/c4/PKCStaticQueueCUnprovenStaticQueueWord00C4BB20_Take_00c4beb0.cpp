// PKCStaticQueue<unsigned long>::Pop() -- slot 0: an empty queue is traced (PKCStaticQueue.h line 67); take the oldest item and count it off.
// Leaf: ?Pop@?$PKCStaticQueue@K@@UAEKXZ
// Flags: /EHsc
// Class: PKCStaticQueue<unsigned long> of libpk/PKCStaticQueue.h, table 0x012B8364, the queue of PKCBufferedReader; descriptive (no PDB covers libpk).
// Calls OldestIndex 0x00C4BF80.
#define FABLE_RETAIL_PKCSTATICQUEUE_PUSH_POP
#include "libpk/PKCStaticQueue.h"

template unsigned long PKCStaticQueue<unsigned long>::Pop();
