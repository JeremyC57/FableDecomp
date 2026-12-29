// void __fastcall std::sort<struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry> *, class CKeyPairCompareLess<enum EBodyLocation, class CWoundMorphs::CEntry>>(struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry> *, struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry> *, class CKeyPairCompareLess<enum EBodyLocation, class CWoundMorphs::CEntry>)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007597C0.
// Leaf: ??$sort@PAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@std@@YIXPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@0@0V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@Z
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CWoundMorphs.h"
#include "engine/CVectorMap.h"
template void __fastcall std::sort<std::pair<EBodyLocation, CWoundMorphs::CEntry> *, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> >(std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry> *, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry>);
