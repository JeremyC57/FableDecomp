// std::__adjust_heap of std::pair<long, CCountedPointer<CRegionConnectionNode> >
// Leaf: ??$__adjust_heap@PAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@Z
// Flags: /Gr
// Retail: Fable.exe @ 0x00828DC0
// Body: the shared template (stlport/fable_containers.h); element type of the callers in the same instantiation
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
class CRegionConnectionNode;
typedef std::pair<long, CCountedPointer<CRegionConnectionNode> > SElement;
typedef CKeyPairCompareLess<long, CCountedPointer<CRegionConnectionNode> > SCompare;
template void __fastcall std::__adjust_heap(SElement*, int, int, SElement, SCompare);
