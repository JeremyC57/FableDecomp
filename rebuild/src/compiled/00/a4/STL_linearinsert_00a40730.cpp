// Leaf: ??$__linear_insert@PAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@U12@V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@std@@YIXPAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@0@0U10@V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "engine/CSoundManagerLH.h"
typedef CCharString Key;
typedef CSoundAtmosLH* Value;
typedef std::pair<Key,Value> Entry;
typedef CKeyPairCompareLess<Key,Value> Ordering;
template void FABLE_FASTCALL std::__linear_insert<Entry*,Entry,Ordering>(Entry*,Entry*,Entry,Ordering);