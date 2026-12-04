// Leaf: ??$__uninitialized_fill_n@PAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@IU12@@std@@YIPAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@0@PAU10@IABU10@ABU__false_type@0@@Z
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
template Entry* std::__uninitialized_fill_n<Entry*,unsigned int,Entry>(Entry*,unsigned int,const Entry&,const std::__false_type&);