// Flags: /Gr
// Leaf: ?push_back@?$vector@U?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@V?$allocator@U?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@PAVCSoundAtmosLH@@@2@@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CSoundManagerLH.h"
typedef CCharString Key;
typedef CSoundAtmosLH* Value;
typedef std::pair<Key, Value> Entry;
template void std::vector<Entry>::push_back(const Entry&);