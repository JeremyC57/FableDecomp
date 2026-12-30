// void __fastcall std::__adjust_heap<struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry> *, int, struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry>, class CKeyPairCompareLess<enum EBodyLocation, class CWoundMorphs::CEntry>>(struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry> *, int, int, struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry>, class CKeyPairCompareLess<enum EBodyLocation, class CWoundMorphs::CEntry>)
// Leaf: ??$__adjust_heap@PAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@HU12@V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@std@@YIXPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@0@HHU10@V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00758910.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#include "stlport/fable_containers.h"
#include "engine/CWoundMorphs.h"
#include "engine/CVectorMap.h"
template void __fastcall std::__adjust_heap<std::pair<EBodyLocation, CWoundMorphs::CEntry> *, int, std::pair<EBodyLocation, CWoundMorphs::CEntry>, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> >(std::pair<EBodyLocation, CWoundMorphs::CEntry> *, int, int, std::pair<EBodyLocation, CWoundMorphs::CEntry>, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry>);
