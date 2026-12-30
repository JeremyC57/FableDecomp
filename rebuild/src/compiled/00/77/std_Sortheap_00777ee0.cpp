// void std::sort_heap<long *, std::less<long>>(long *, long *, std::less<long>)
// Flags: /Gr
// Leaf: ??$sort_heap@PAJU?$less@J@std@@@std@@YIXPAJ0U?$less@J@0@@Z
// Retail: Fable.exe @ 0x00777EE0, 123 bytes (/O2). Callee: STLport __push_heap<long*,int,long,less<long>> (catalog `_Push_heap<float*,...>`, propagated)
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#include "stlport/fable_containers.h"
template void __fastcall std::sort_heap(long*, long*, std::less<long>);
