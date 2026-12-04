#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
// Leaf: ??$__introsort_loop@PAU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@U12@HV?$CKeyPairCompareLess@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@@@std@@YIXPAU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@0@00HV?$CKeyPairCompareLess@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@@@Z
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "engine/CSoundManagerLH.h"
typedef std::pair<std::pair<CCharString,CCharString>,CSoundAtmosChannelLH*> Entry;
typedef CKeyPairCompareLess<std::pair<CCharString,CCharString>,CSoundAtmosChannelLH*> Ordering;
template void FABLE_FASTCALL std::__introsort_loop<Entry*,Entry,int,Ordering>(Entry*,Entry*,Entry*,int,Ordering);