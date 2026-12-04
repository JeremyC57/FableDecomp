// Leaf: ??$__median@U?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@std@@YIABU?$pair@VCCharString@@PAVCSoundAtmosLH@@@0@ABU10@00V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "engine/CSoundManagerLH.h"
typedef CCharString Key;
typedef CSoundAtmosLH* Value;
typedef std::pair<Key,Value> Entry;
typedef CKeyPairCompareLess<Key,Value> Ordering;
template const Entry& FABLE_FASTCALL std::__median<Entry,Ordering>(const Entry&,const Entry&,const Entry&,Ordering);