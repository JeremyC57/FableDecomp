// Leaf: ??$sort@PAU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@V?$CKeyPairCompareLess@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@@@std@@YIXPAU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@0@0V?$CKeyPairCompareLess@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@@@Z
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "stlport/fable_containers.h"
#include "fable_string.h"
class CSoundAtmosLH;
class CSoundAtmosChannelLH;
#include "engine/CVectorMap.h"

typedef std::pair<std::pair<CCharString, CCharString>, CSoundAtmosChannelLH*> Entry;
typedef CKeyPairCompareLess<std::pair<CCharString, CCharString>, CSoundAtmosChannelLH*> Ordering;
template void FABLE_FASTCALL std::sort<Entry*, Ordering>(Entry*, Entry*, Ordering);