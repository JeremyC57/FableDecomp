// std::vector<std::pair<long, long> >, scalar deleting destructor -- frees the store, then the vector for bit 0 of the flags
// Leaf: ??_G?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BBA28, 36 bytes, `ret 4`; size-optimised TU. Caller: std::__destroy_aux 0x005BBDCC.
// Callees: free 0x00BFEA14, operator delete 0x00BFE9BC.
// Form: STLport's std::_Destroy of the vector calls it; the compiler writes the deleting destructor for that call.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
template void std::_Destroy(std::vector<std::pair<long, long> >*);
