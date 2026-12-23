// CVectorMap<unsigned long, long>::Sort() -- std::sort over the elements with Compare, then clear Dirty
// Leaf: ?Sort@?$CVectorMap@KJV?$CKeyPairCompareLess@KJ@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B8990; unreferenced in retail (no call, no data).
// Identity: it calls the std::sort instance 0x009B8520, which the landed 0x00A38FE0 binds with this element.
// Twin: 0x009B8AB0 is the Update of the same map.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned long, long>::Sort();
