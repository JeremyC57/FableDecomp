// CThingSearchTools::GetAllLeafThings(const CFilter_Bind2<IsInQuestOrNullQuest, OverlappingArea>& filter, list<const CThingPhysical*>& result) -- appends every scan-visible AI creature (the leaf type list 1) that is in the quest (or no quest) and whose ceil-rounded bounding circle overlaps the area
// Leaf: ??$GetAllLeafThings@VCThingAICreature@@V?$list@PBVCThingPhysical@@V?$allocator@PBVCThingPhysical@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_IsInQuestOrNullQuest@@VCThingFilter_OverlappingArea@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind2@VCThingFilter_IsInQuestOrNullQuest@@VCThingFilter_OverlappingArea@@@@AAV?$list@PBVCThingPhysical@@V?$allocator@PBVCThingPhysical@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00516830, 368 bytes (+ padding to 370), `ret 8`, ebp frame; one caller 0x0050AA06.
// Callees: PeekTypeList(long) 0x0049C780, CThingFilter_IsInQuestOrNullQuest::operator() 0x006A7C60, CTCPhysicsBase::
//   GetBoundingInfo(C3DVector&, float&) const 0x006AF640, _ftol 0x00BFEA70 (six conversions), malloc 0x00BFEA0E (list node).
// Form: explicit instantiation of the shared body in engine/CThingSearchTools.h on the real element and filter types.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_MINIMAP_AREA_FILTER_PASS31
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_NAVIGATION_FILTERS_PASS33   // the filter body, expanded in place
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_CTCPHYSICSBASE_FLAT_GETBOUNDINGINFO
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingAICreature.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_IsInQuestOrNullQuest.h"
#include "engine/CThingFilter_OverlappingArea.h"
typedef CFilter_Bind2<CThingFilter_IsInQuestOrNullQuest, CThingFilter_OverlappingArea> TFilter;
template void CThingSearchTools::GetAllLeafThings<CThingAICreature, std::list<const CThingPhysical*>, TFilter>(const TFilter&, std::list<const CThingPhysical*>&) const;
