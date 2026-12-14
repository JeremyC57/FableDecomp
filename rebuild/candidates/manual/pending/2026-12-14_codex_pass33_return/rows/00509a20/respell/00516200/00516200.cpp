#define FABLE_RETAIL_C2DBOXI
// Flags: /Gr
// Leaf: ??$GetAllThings@VCThingPhysical@@V?$list@PBVCThingPhysical@@V?$allocator@PBVCThingPhysical@@@std@@@std@@V?$CFilter_Bind3@VCThingFilter_OverlappingArea@@VCThingFilter_HasNavigationInformation@@VCThingFilter_IsInQuestOrNullQuest@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind3@VCThingFilter_OverlappingArea@@VCThingFilter_HasNavigationInformation@@VCThingFilter_IsInQuestOrNullQuest@@@@AAV?$list@PBVCThingPhysical@@V?$allocator@PBVCThingPhysical@@@std@@@std@@@Z
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGPHYSICAL_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_TYPEMASK
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_NAVIGATION_FILTERS_PASS33
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_MINIMAP_AREA_FILTER_PASS31
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#include "fable_string.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_OverlappingArea.h"
#include "engine/CThingFilter_HasNavigationInformation.h"
#include "engine/CThingFilter_IsInQuestOrNullQuest.h"
#include "engine/CFilter_Bind3.h"
typedef CFilter_Bind3<CThingFilter_OverlappingArea,CThingFilter_HasNavigationInformation,CThingFilter_IsInQuestOrNullQuest> NavFilter;
typedef std::list<const CThingPhysical*> Results;
template void CThingSearchTools::GetAllThings<CThingPhysical, Results, NavFilter>(const NavFilter&,Results&) const;
