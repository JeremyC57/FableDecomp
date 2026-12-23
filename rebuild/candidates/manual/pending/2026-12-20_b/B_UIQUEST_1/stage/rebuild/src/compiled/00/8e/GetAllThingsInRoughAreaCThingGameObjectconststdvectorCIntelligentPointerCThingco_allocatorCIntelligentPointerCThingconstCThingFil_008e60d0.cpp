// CThingSearchTools::GetAllThingsInRoughArea<CThing, std::vector<CThing*>, CFilter_Bind3<CanCollideOrInteractWithThing, OverlappingSphere, HasTC> >(area, filter, result) const -- every thing in the rough area that passes the physics filters
// Leaf: ??$GetAllThingsInRoughArea@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@V?$CFilter_Bind3@VCThingFilter_CanCollideOrInteractWithThing@@VCThingFilter_OverlappingSphere@@VCThingFilter_HasTC@@@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind3@VCThingFilter_CanCollideOrInteractWithThing@@VCThingFilter_OverlappingSphere@@VCThingFilter_HasTC@@@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E60D0, 704 bytes, `ret 0Ch`. Caller: CTCPhysicsStandard::GetPossibleInteractedWithList 0x008E57D0.
// Name: Ego_r.pdb and FableWin.pdb list this instance with T = CThing. Its filter's call operator is the row before it, 0x008E6030.
// Callees: GetAllThingMapsInArea 0x0049C6F0, ClipAndConvertWorldMapAreaToLocalArea 0x0049C700, the filters 0x006A8370 and 0x006A80A0,
//   CTCPhysicsBase::GetBoundingInfo 0x006AF640, vector<CThing*>::_M_insert_overflow 0x00436AC0, memmove.
// Form: explicit instantiation of the shared header's body in the original text (ROUGHAREA_EGOD with the inline PeekCell).
//   CThingFilter_CanCollideOrInteractWithThing has no shared header.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_NAVIGATION_FILTERS_PASS33
#define FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGSPHERE_FORCEINLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#include <stddef.h>
class CTCMapwho;
#include "engine/CThing.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CFilter_Bind3.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_OverlappingSphere.h"

class CThingFilter_CanCollideOrInteractWithThing : public std::unary_function<CThing, bool> {
    const CTCPhysicsBase* TCPhysics;
    bool ExcludeCreatures;
public:
    bool operator()(const CThing&) const;   // 0x006A8370
};

template void CThingSearchTools::GetAllThingsInRoughArea<CThing, std::vector<CThing*>,
    CFilter_Bind3<CThingFilter_CanCollideOrInteractWithThing, CThingFilter_OverlappingSphere, CThingFilter_HasTC> >(
    const C2DBoxI&, const CFilter_Bind3<CThingFilter_CanCollideOrInteractWithThing, CThingFilter_OverlappingSphere, CThingFilter_HasTC>&,
    std::vector<CThing*>&) const;
