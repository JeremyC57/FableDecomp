// std::vector<unsigned long>::clear() -- STLport 4.6: erase(begin(), end())
// Leaf: ?clear@?$vector@KV?$allocator@K@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005156D0, 69 bytes.
// Caller: CPersistContext::Transfer<std::vector<unsigned long> > 0x005E9840.
// Shape: erase with STLport's __copy_trivial expanded; the memmove 0x00BFEAE6 of zero bytes stays in the code.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27
#define FABLE_RETAIL_STLP_VECTOR_ULONG_RESIZE_ERASE_SIZE_OWNERS   // the unused copy of erase has the form of its home 0x0046496F
#include "stlport/fable_containers.h"
template void std::vector<unsigned long>::clear();
