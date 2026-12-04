// Leaf: ??$__final_insertion_sort@PAU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@V?$CKeyPairCompareLess@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@@@std@@YIXPAU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@0@0V?$CKeyPairCompareLess@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@@@Z
#define FABLE_RETAIL_STLP_FINAL_INSERTION_SORT_BODY
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "engine/CSoundManagerLH.h"
typedef std::pair<std::pair<CCharString,CCharString>,CSoundAtmosChannelLH*> Entry;
typedef CKeyPairCompareLess<std::pair<CCharString,CCharString>,CSoundAtmosChannelLH*> Ordering;
template void FABLE_FASTCALL std::__final_insertion_sort<Entry*,Ordering>(Entry*,Entry*,Ordering);