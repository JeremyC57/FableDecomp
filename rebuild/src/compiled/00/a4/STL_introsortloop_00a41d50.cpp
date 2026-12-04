#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
// Leaf: ??$__introsort_loop@PAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@U12@HV?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@std@@YIXPAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@0@00HV?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@Z
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "engine/CSoundManagerLH.h"
typedef std::pair<CCharString,CSoundAtmosLH*> Entry;
typedef CKeyPairCompareLess<CCharString,CSoundAtmosLH*> Ordering;
template void FABLE_FASTCALL std::__introsort_loop<Entry*,Entry,int,Ordering>(Entry*,Entry*,Entry*,int,Ordering);