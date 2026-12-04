// Leaf: ?LowerBound@?$CVectorMap@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@V?$CKeyPairCompareLess@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@@@@QBEPBU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@ABU?$pair@VCCharString@@V1@@3@@Z
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_COUNT_FIRST
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "engine/CSoundManagerLH.h"
typedef std::pair<CCharString,CCharString> Key;
typedef CSoundAtmosChannelLH* Value;
typedef std::pair<Key,Value> Entry;
typedef CKeyPairCompareLess<Key,Value> Ordering;
template const Entry* CVectorMap<Key,Value>::LowerBound(const Key&) const;