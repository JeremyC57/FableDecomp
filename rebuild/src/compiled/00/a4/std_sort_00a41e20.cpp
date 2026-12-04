// Leaf: ??$sort@PAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@std@@YIXPAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@0@0V?$CKeyPairCompareLess@VCCharString@@PAVCSoundAtmosLH@@@@@Z
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "stlport/fable_containers.h"
#include "fable_string.h"
class CSoundAtmosLH;
class CSoundAtmosChannelLH;
#include "engine/CVectorMap.h"

typedef std::pair<CCharString, CSoundAtmosLH*> Entry;
typedef CKeyPairCompareLess<CCharString, CSoundAtmosLH*> Ordering;
template void FABLE_FASTCALL std::sort<Entry*, Ordering>(Entry*, Entry*, Ordering);