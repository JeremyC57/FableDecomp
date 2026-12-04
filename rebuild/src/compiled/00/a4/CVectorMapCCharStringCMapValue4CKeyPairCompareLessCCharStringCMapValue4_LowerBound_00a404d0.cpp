// Leaf: ?LowerBound@?$CVectorMap@VCCharString@@PAVCSoundAtmosLH@@V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@@QBEPBU?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@ABVCCharString@@@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "engine/CSoundManagerLH.h"
typedef CCharString Key;
typedef CSoundAtmosLH* Value;
typedef std::pair<Key,Value> Entry;
typedef CKeyPairCompareLess<Key,Value> Ordering;
template const Entry* CVectorMap<Key,Value>::LowerBound(const Key&) const;