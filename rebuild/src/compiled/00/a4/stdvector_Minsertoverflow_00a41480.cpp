// Flags: /Gr
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@V?$allocator@U?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@@2@@std@@IAEXPAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@2@ABU32@ABU__false_type@2@I_N@Z
#define FABLE_RETAIL_ATMOS_CHANNEL_KEY_CONSTRUCTOR
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "engine/CSoundManagerLH.h"
typedef std::pair<CCharString,CSoundAtmosLH*> Entry;
template void std::vector<Entry>::_M_insert_overflow(Entry*, const Entry&, const std::__false_type&, unsigned int, bool);