// CThingSearchTools::GetPBestLeafThing<CFilter_Bind2<CThingFilter_NoiseCameFromThing, CThingFilter_NoiseCanBeHeardFromPosition>, CThingCompare_GetMostRecentlyCreatedThing, CThingNoise>(..) const -- the most recently created live noise that passes both bound filters
// Leaf: ??$GetPBestLeafThing@V?$CFilter_Bind2@VCThingFilter_NoiseCameFromThing@@VCThingFilter_NoiseCanBeHeardFromPosition@@@@VCThingCompare_GetMostRecentlyCreatedThing@@VCThingNoise@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind2@VCThingFilter_NoiseCameFromThing@@VCThingFilter_NoiseCanBeHeardFromPosition@@@@ABVCThingCompare_GetMostRecentlyCreatedThing@@PAPAVCThingNoise@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007461C0, 160 bytes (`ret 0Ch`).
// Callees: PeekTypeList 0x0049C780 (type list 14: noises), CThingFilter_NoiseCameFromThing::operator() 0x006A81F0,
//   CThingFilter_NoiseCanBeHeardFromPosition::operator() 0x006A8240. The comparison is expanded in place.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_HEARING
#define FABLE_RETAIL_CTHINGFILTER_NOISECAMEFROMTHING_DECL
#define FABLE_RETAIL_CTHINGFILTER_NOISECANBEHEARDFROMPOSITION_DECL
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#include "engine/CThing.h"
class CEnginePrimitivePrepareInfo;
#include "engine/CThingNoise.h"
#include "engine/CThingNoiseFilters.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
typedef CFilter_Bind2<CThingFilter_NoiseCameFromThing, CThingFilter_NoiseCanBeHeardFromPosition> CNoiseFilter;
template bool CThingSearchTools::GetPBestLeafThing<CNoiseFilter, CThingCompare_GetMostRecentlyCreatedThing, CThingNoise>(const CNoiseFilter&, const CThingCompare_GetMostRecentlyCreatedThing&, CThingNoise**) const;
