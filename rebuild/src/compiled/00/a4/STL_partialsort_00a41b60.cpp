// Leaf: ??$__partial_sort@PAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@U12@V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@std@@YIXPAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@0@000V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "engine/CSoundManagerLH.h"
typedef CCharString Key;
typedef CSoundAtmosLH* Value;
typedef std::pair<Key,Value> Entry;
typedef CKeyPairCompareLess<Key,Value> Ordering;
template void FABLE_FASTCALL std::__partial_sort<Entry*,Entry,Ordering>(Entry*,Entry*,Entry*,Entry*,Ordering);