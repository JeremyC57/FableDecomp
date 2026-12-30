// struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry> * __fastcall std::__unguarded_partition<struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry> *, struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry>, class CKeyPairCompareLess<enum EBodyLocation, class CWoundMorphs::CEntry>>(struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry> *, struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry> *, struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry>, class CKeyPairCompareLess<enum EBodyLocation, class CWoundMorphs::CEntry>)
// Leaf: ??$__unguarded_partition@PAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@U12@V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@std@@YIPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@0@PAU10@0U10@V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00758B70.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "stlport/fable_containers.h"
#include "engine/CWoundMorphs.h"
#include "engine/CVectorMap.h"
template std::pair<EBodyLocation, CWoundMorphs::CEntry> * __fastcall std::__unguarded_partition<std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry>, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> >(std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry>, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry>);
