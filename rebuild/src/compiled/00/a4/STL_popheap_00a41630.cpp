// Leaf: ??$__pop_heap@PAU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@U12@V?$CKeyPairCompareLess@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@@H@std@@YIXPAU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@0@00U10@V?$CKeyPairCompareLess@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@@PAH@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_HEAP
#include "engine/CSoundManagerLH.h"
typedef std::pair<CCharString,CCharString> Key;
typedef CSoundAtmosChannelLH* Value;
typedef std::pair<Key,Value> Entry;
typedef CKeyPairCompareLess<Key,Value> Ordering;
template void FABLE_FASTCALL std::__pop_heap<Entry*,Entry,Ordering,int>(Entry*,Entry*,Entry*,Entry,Ordering,int*);