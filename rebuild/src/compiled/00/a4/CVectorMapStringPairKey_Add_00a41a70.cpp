// Flags: /Gr
// Leaf: ?Insert@?$CVectorMap@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@V?$CKeyPairCompareLess@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@@@@QAEXABU?$pair@VCCharString@@V1@@std@@ABQAVCSoundAtmosChannelLH@@@Z
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CSoundManagerLH.h"
typedef std::pair<CCharString,CCharString> Key;
typedef CSoundAtmosChannelLH* Value;
template void CVectorMap<Key,Value>::Insert(const Key&,Value const&);