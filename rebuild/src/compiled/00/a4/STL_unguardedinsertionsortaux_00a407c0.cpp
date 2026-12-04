// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@U12@V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@std@@YIXPAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@0@00V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@Z
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "engine/CSoundManagerLH.h"
typedef std::pair<CCharString,CSoundAtmosLH*> Entry;
typedef CKeyPairCompareLess<CCharString,CSoundAtmosLH*> Ordering;
template void FABLE_FASTCALL std::__unguarded_insertion_sort_aux<Entry*,Entry,Ordering>(Entry*,Entry*,Entry*,Ordering);