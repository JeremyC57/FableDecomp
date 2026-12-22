// std::vector<PKCRequest*>::~vector() -- free the block, then clear the three pointers
// Leaf: ??1?$vector@PAUPKCRequest@@V?$allocator@PAUPKCRequest@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14490.
// Name: standard library (Dinkumware) spelling: destructor of the member at +0x18 of the worker queue 0x00C14630 / 0x00C26C10; its _Insert_n is the landed 0x00C14270.
#include "libpk/DinkumwareVector.h"

struct PKCRequest;
template std::vector<PKCRequest*>::~vector();
