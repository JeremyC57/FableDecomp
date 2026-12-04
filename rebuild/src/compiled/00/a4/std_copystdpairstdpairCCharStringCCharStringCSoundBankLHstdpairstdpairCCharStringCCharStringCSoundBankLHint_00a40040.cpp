// Leaf: ??$__copy@PAU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@PAU12@H@std@@YIPAU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /Gr
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "engine/CSoundManagerLH.h"
typedef std::pair<std::pair<CCharString,CCharString>,CSoundAtmosChannelLH*> Entry;
template Entry* std::__copy<Entry*, Entry*, int>(Entry*, Entry*, Entry*, std::random_access_iterator_tag const&, int*);