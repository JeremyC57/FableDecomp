// void std::__push_heap<std::pair<long, CCountedPointer<CContainmentVolume>> *, int, std::pair<long, CCountedPointer<CContainmentVolume>>, CKeyPairCompareLess<long, CCountedPointer<CContainmentVolume>>>(std::pair<long, CCountedPointer<CContainmentVolume>> *, int, int, std::pair<long, CCountedPointer<C
// Leaf: ??$__push_heap@PAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00825270.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
#include "engine/CContainmentVolume.h"
#include "engine/CVectorMap.h"

typedef std::pair<long, CCountedPointer<CContainmentVolume> > CVolumePair;
template void __fastcall std::__push_heap(std::pair<long, CCountedPointer<CContainmentVolume> >*, int, int, std::pair<long, CCountedPointer<CContainmentVolume> >, CKeyPairCompareLess<long, CCountedPointer<CContainmentVolume> >);
