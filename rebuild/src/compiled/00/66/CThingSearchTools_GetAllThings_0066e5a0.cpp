// CThingSearchTools::GetAllThings<CThingBuilding, vector<CThingBuilding*>, CThingFilter_None>(const CThingFilter_None&, vector<CThingBuilding*>&) const -- append every scan-visible building of the class list
// Leaf: ??$GetAllThings@VCThingBuilding@@V?$vector@PAVCThingBuilding@@V?$allocator@PAVCThingBuilding@@@std@@@std@@VCThingFilter_None@@@CThingSearchTools@@QBEXABVCThingFilter_None@@AAV?$vector@PAVCThingBuilding@@V?$allocator@PAVCThingBuilding@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066E5A0, 404 bytes.
// Callees: PeekClassList 0x0049C770, vector::_M_insert_overflow.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGBUILDING_TYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_None.h"
template void CThingSearchTools::GetAllThings<CThingBuilding, std::vector<CThingBuilding*>, CThingFilter_None>(const CThingFilter_None&, std::vector<CThingBuilding*>&) const;
