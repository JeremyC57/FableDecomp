// Leaf: ??$__make_heap@PAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@U12@H@std@@YIXPAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@0@0V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@0PAH@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#include "engine/CSoundManagerLH.h"
typedef CCharString Key;
typedef CSoundAtmosLH* Value;
typedef std::pair<Key,Value> Entry;
typedef CKeyPairCompareLess<Key,Value> Ordering;
template void FABLE_FASTCALL std::__make_heap<Entry*,Ordering,Entry,int>(Entry*,Entry*,Ordering,Entry*,int*);