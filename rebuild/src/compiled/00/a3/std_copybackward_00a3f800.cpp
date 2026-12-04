// Leaf: ??$__copy_backward@PAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@PAU12@H@std@@YIPAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "engine/CSoundManagerLH.h"
typedef CCharString Key;
typedef CSoundAtmosLH* Value;
typedef std::pair<Key,Value> Entry;
typedef CKeyPairCompareLess<Key,Value> Ordering;
template Entry* FABLE_FASTCALL std::__copy_backward<Entry*,Entry*,int>(Entry*,Entry*,Entry*,const std::random_access_iterator_tag&,int*);