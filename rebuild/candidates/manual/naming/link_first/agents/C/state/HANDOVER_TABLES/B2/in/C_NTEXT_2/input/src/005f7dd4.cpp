// Leaf: ??$__push_heap@PAU?$pair@JJ@std@@HU12@V?$CKeyPairCompareLess@JJ@@@std@@YIXPAU?$pair@JJ@0@HHU10@V?$CKeyPairCompareLess@JJ@@@Z
// Flags: /Gr
// void __fastcall std::__push_heap<struct std::pair<long, long> *, int, struct std::pair<long, long>, class CKeyPairCompareLess<long, long>>(struct std::pair<long, long> *, int, int, struct std::pair<long, long>, class CKeyPairCompareLess<long, long>)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F7DD4.
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#pragma optimize("s", on)
template void __fastcall std::__push_heap<std::pair<long, long> *, int, std::pair<long, long>, CKeyPairCompareLess<long, long> >(std::pair<long, long> *, int, int, std::pair<long, long>, CKeyPairCompareLess<long, long>);
