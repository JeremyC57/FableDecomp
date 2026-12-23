// CVectorMap<unsigned long, long>::Update() -- if Dirty: std::sort over the elements, then clear Dirty
// Leaf: ?Update@?$CVectorMap@KJV?$CKeyPairCompareLess@KJ@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B8AB0; unreferenced in retail (no call, no data).
// Identity: it calls the std::sort instance 0x009B8520, which the landed 0x00A38FE0 binds with this element.
// Twin: 0x009B8990 is the Sort of the same map.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned long, long>::Update();
