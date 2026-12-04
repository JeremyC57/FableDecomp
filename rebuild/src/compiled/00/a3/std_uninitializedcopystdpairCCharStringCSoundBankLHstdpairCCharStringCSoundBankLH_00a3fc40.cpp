// Leaf: ??$__uninitialized_copy@PAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@0@PAU10@00ABU__false_type@0@@Z
// Flags: /Gr
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "engine/CSoundManagerLH.h"
typedef CCharString Key;
typedef CSoundAtmosLH* Value;
typedef std::pair<Key,Value> Entry;
typedef CKeyPairCompareLess<Key,Value> Ordering;
template Entry* std::__uninitialized_copy<Entry*,Entry*>(Entry*,Entry*,Entry*,const std::__false_type&);