// PKCStaticQueue<unsigned long>::Push(item) -- slot 1: a full queue is traced (PKCStaticQueue.h line 57); store the item at the write index, step the index around the capacity, return the new count.
// Leaf: ?Push@?$PKCStaticQueue@K@@UAEJPBK@Z
// Flags: /EHsc
// Class: PKCStaticQueue<unsigned long> of libpk/PKCStaticQueue.h, table 0x012B8364, the queue of PKCBufferedReader; descriptive (no PDB covers libpk).
// The same body for a file request is the landed 0x00C1AEC0.
#define FABLE_RETAIL_PKCSTATICQUEUE_PUSH_POP
#include "libpk/PKCStaticQueue.h"

template long PKCStaticQueue<unsigned long>::Push(const unsigned long*);
