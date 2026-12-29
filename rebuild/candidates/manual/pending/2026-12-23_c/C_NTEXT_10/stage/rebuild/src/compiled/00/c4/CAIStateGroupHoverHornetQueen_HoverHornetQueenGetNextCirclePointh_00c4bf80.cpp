// PKCStaticQueue<unsigned long>::OldestIndex() -- the write index minus the count, wrapped by the capacity.
// Leaf: ?OldestIndex@?$PKCStaticQueue@K@@QAEHXZ
// Class: PKCStaticQueue<unsigned long> of libpk/PKCStaticQueue.h, table 0x012B8364, the queue of PKCBufferedReader; descriptive (no PDB covers libpk).
// Called by Pop 0x00C4BEB0. Was CAIStateGroup_HoverHornetQueen::GetNextCirclePoint_h, a propagated label.
#define FABLE_RETAIL_PKCSTATICQUEUE_BODIES
#include "libpk/PKCStaticQueue.h"

template int PKCStaticQueue<unsigned long>::OldestIndex();
