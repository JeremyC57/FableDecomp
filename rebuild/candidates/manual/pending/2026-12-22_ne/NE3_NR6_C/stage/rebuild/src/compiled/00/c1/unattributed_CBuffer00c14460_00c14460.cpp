// std::vector<PKCStreamRequest*>::~vector() -- free the block, then clear the three pointers
// Leaf: ??1?$vector@PAUPKCStreamRequest@@V?$allocator@PAUPKCStreamRequest@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14460.
// Name: standard library (Dinkumware) spelling: destructor of the member at +0x18 of the stream worker queue 0x00C14560 / 0x00C27070; its _Insert_n is the landed 0x00C14080.
#include "libpk/DinkumwareVector.h"

struct PKCStreamRequest;
template std::vector<PKCStreamRequest*>::~vector();
