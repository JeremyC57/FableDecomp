// PKCStaticQueue<SDecoderMessage>::OldestIndex() -- the write index minus the number of used slots, wrapped at the capacity.
// Leaf: ?OldestIndex@?$PKCStaticQueue@USDecoderMessage@@@@QAEHXZ
// Naming (R1, 2026-12-24): the self was ?GetNextCirclePoint@CAIStateGroup_HoverHornetQueen@@QAIJPAX@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C48F20.
#define FABLE_RETAIL_PKCSTATICQUEUE_BODIES
#include "libpk/PKCStaticQueue.h"
struct SDecoderMessage;

template int PKCStaticQueue<SDecoderMessage>::OldestIndex();
