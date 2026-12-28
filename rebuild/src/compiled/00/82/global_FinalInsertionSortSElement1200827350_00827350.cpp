// void std::__final_insertion_sort<std::pair<long, CCountedPointer<CContainmentVolume>> *, CKeyPairCompareLess<long, CCountedPointer<CContainmentVolume>>>(std::pair<long, CCountedPointer<CContainmentVolume>> *, std::pair<long, CCountedPointer<CContainmentVolume>> *, CKeyPairCompareLess<long, CCountedP
// Leaf: ??$__final_insertion_sort@PAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@std@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@0@0V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00827350, oracle length 80 bytes.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_FINAL_INSERTION_SORT_BODY
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CContainmentVolume.h"
#include "engine/CVectorMap.h"

typedef std::pair<long, CCountedPointer<CContainmentVolume> > CVolumePair;
template void __fastcall std::__final_insertion_sort(std::pair<long, CCountedPointer<CContainmentVolume> >*, std::pair<long, CCountedPointer<CContainmentVolume> >*, CKeyPairCompareLess<long, CCountedPointer<CContainmentVolume> >);
