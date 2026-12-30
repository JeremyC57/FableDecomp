// CThingSearchTools::GetAllThings(filter, result) const for things in a quest region with a component inside an area
// Leaf: ??$GetAllThings@VCThing@@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@V?$CFilter_Bind3@VCThingFilter_IsInQuestOrNullQuest@@VCThingFilter_HasTC@@VCThingFilter_InArea@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind3@VCThingFilter_IsInQuestOrNullQuest@@VCThingFilter_HasTC@@VCThingFilter_InArea@@@@AAV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z
// Name: all three PDBs.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00518850, 175 bytes.
// The filter is CFilter_Bind3<CThingFilter_IsInQuestOrNullQuest, CThingFilter_HasTC, CThingFilter_InArea>, the result a vector<const CThing*>.
// Its one caller is CWorldMap::GetMapNavigationAreaInit 0x0050A650. Callees: PeekClassList 0x0049C770, the three filters 0x006A7C60, 0x006A80A0,
// 0x006A7990, vector<const CThing*>::_M_insert_overflow 0x0049C370. Body: the member template of engine/CThingSearchTools.h.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_IsInQuestOrNullQuest.h"
#include "engine/CThingFilter_InArea.h"
#include "engine/CFilter_Bind3.h"
typedef CFilter_Bind3<CThingFilter_IsInQuestOrNullQuest, CThingFilter_HasTC, CThingFilter_InArea> CRegionEntranceFilter;
template void CThingSearchTools::GetAllThings<CThing, std::vector<const CThing*>, CRegionEntranceFilter>(const CRegionEntranceFilter&, std::vector<const CThing*>&) const;
