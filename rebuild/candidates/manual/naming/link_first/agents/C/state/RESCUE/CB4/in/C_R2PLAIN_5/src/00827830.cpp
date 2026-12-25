// CVectorMap<...>::Sort() of std::pair<long, CCountedPointer<CContainmentVolume> >
// Leaf: ?Sort@?$CVectorMap@JV?$CCountedPointer@VCContainmentVolume@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@@QAEXXZ
// Retail: Fable.exe @ 0x00827830
// Body: the shared template (engine/CVectorMap.h); element type of the callers in the same instantiation
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
class CContainmentVolume;
template void CVectorMap<long, CCountedPointer<CContainmentVolume>, CKeyPairCompareLess<long, CCountedPointer<CContainmentVolume> > >::Sort();
