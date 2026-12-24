// std::vector<unsigned long>::clear() -- erase(begin(), end()) with STLport's __copy_trivial inlined
// Leaf: ?clear@?$vector@KV?$allocator@K@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005156D0, length 41 bytes.
// The caller is
// CPersistContext::Transfer<signed char> @ 0x005E9840 on its second argument. The body is
// `finish = __copy_trivial(end(), end(), begin())`: the `(last == first) ? result : memmove(...) + n`
// form keeps the never-true `cmp eax,eax` test and the zero-length `memmove` + `add` tail that VC7.1
// cannot fold through the by-value pointer temporaries.
// STLport __copy_trivial: byte block move, returns the advanced destination.
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x00616C30 of the same function)
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
template void std::vector<unsigned long, std::allocator<unsigned long> >::clear();
