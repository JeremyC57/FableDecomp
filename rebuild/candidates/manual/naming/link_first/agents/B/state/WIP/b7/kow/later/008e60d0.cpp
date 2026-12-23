// CThingSearchTools::GetAllThingsInRoughArea<CThing, std::vector<CThing*>, CFilter_Bind3<...> >(const C2DBoxI& area, const Filter& filter, std::vector<CThing*>& result) const
// Leaf: ??$GetAllThingsInRoughArea@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@V?$CFilter_Bind3@VCThingFilter_CanCollideOrInteractWithThing@@VCThingFilter_OverlappingSphere@@VCThingFilter_HasTC@@@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind3@VCThingFilter_CanCollideOrInteractWithThing@@VCThingFilter_OverlappingSphere@@VCThingFilter_HasTC@@@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E60D0, 704 bytes, thiscall, `ret 0xc`.
// Name: Ego_r.pdb and FableWin.pdb, with T = CThing (not const). Caller: CTCPhysicsStandard::GetPossibleInteractedWithList 0x008E57D0. Was the stand-in class
//   CThingSearchTools_Calls. Filters in retail order: CanCollideOrInteractWithThing 0x006A8370, OverlappingSphere (expanded, GetBoundingInfo 0x006AF640),
//   HasTC 0x006A80A0. Other callees: 0x0049C6F0, 0x0049C700, std::vector<CThing*>::_M_insert_overflow 0x00436AC0, memmove 0x00BFEAE6.
// Body: the shared template of engine/CThingSearchTools.h on the define set of the landed 0x00746560 (Bind3, vector<const CThing*>).
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTCPHYSICSBASE_FLAT_GETBOUNDINGINFO
#include <stddef.h>
#include "engine/CThing.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CThingFilter_OverlappingSphere.h"
#include "engine/CThingFilter_HasTC.h"

class CThingFilter_CanCollideOrInteractWithThing { public:                  // kept from the landed row: no shared header for this class
    CTCPhysicsBase* TCPhysics;                                     // +0x00
    bool ExcludeCreatures;                                         // +0x04
    bool operator()(const CThing&) const;                          // 0x006A8370
};
template void CThingSearchTools::GetAllThingsInRoughArea<CThing, std::vector<CThing*>, CFilter_Bind3<CThingFilter_CanCollideOrInteractWithThing, CThingFilter_OverlappingSphere, CThingFilter_HasTC> >(
    const C2DBoxI&, const CFilter_Bind3<CThingFilter_CanCollideOrInteractWithThing, CThingFilter_OverlappingSphere, CThingFilter_HasTC>&, std::vector<CThing*>&) const;
