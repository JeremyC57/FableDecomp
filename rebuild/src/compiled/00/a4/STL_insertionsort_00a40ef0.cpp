// Leaf: ??$__insertion_sort@PAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@std@@YIXPAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@0@0V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@Z
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "engine/CSoundManagerLH.h"
typedef std::pair<CCharString,CSoundAtmosLH*> Entry;
typedef CKeyPairCompareLess<CCharString,CSoundAtmosLH*> Ordering;
template void FABLE_FASTCALL std::__insertion_sort<Entry*,Ordering>(Entry*,Entry*,Ordering);