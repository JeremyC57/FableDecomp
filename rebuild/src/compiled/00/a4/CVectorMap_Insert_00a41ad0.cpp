// Flags: /Gr
// Leaf: ?Insert@?$CVectorMap@VCCharString@@PAVCSoundAtmosLH@@V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@@QAEXABVCCharString@@ABQAVCSoundAtmosLH@@@Z
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CSoundManagerLH.h"
typedef CCharString Key;
typedef CSoundAtmosLH* Value;
template void CVectorMap<Key,Value>::Insert(const Key&,Value const&);