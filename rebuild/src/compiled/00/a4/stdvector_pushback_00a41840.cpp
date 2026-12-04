// Flags: /Gr
// Leaf: ?push_back@?$vector@U?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@V?$allocator@U?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@@2@@std@@QAEXABU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@2@@Z
#define FABLE_RETAIL_ATMOS_CHANNEL_KEY_CONSTRUCTOR
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "engine/CSoundManagerLH.h"
typedef std::pair<std::pair<CCharString,CCharString>,CSoundAtmosChannelLH*> Entry;
template void std::vector<Entry>::push_back(const Entry&);