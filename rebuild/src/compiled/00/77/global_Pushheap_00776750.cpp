// void std::__push_heap<long *, int, long, std::less<long>>(long *, int, int, long, std::less<long>)
// Leaf: ??$__push_heap@PAJHJU?$less@J@std@@@std@@YIXPAJHHJU?$less@J@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00776750, 75 bytes, `ret 0xc`.  No callees.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#include "stlport/fable_containers.h"
template void __fastcall std::__push_heap(long*, int, int, long, std::less<long>);
