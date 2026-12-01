// Leaf: ??$GetAllThingsInRoughArea@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@V?$CFilter_Bind3@VCThingFilter_IsNot@@VCThingFilter_ShotsToCheckForCollisionWith@?A0x8bf1f8f7@@VCThingFilter_SolidToThing@@@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind3@VCThingFilter_IsNot@@VCThingFilter_ShotsToCheckForCollisionWith@?A0x8bf1f8f7@@VCThingFilter_SolidToThing@@@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Flags:
// The shot-definition TU scans all overlapping mapwho cells and appends each eligible thing once.
// Inline-budget: retail expands both filter operators in the search, keeps their exact copies at
// 0x007BEB40 and 0x007C2800, and calls the vector overflow member at 0x00436AC0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_TCDRIVER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_SHOT_COLLISION_PASS30
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_NCREATUREMODE_QUERIES
#include "engine/CThing.h"
#include "engine/C2DBoxI.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CThingFilter_SolidToThing.h"
#include "engine/CThingFilter_ShotsToCheckForCollisionWith.h"

typedef CFilter_Bind3<CThingFilter_IsNot, CThingFilter_ShotsToCheckForCollisionWith,
                      CThingFilter_SolidToThing> ShotCollisionFilter;

template void CThingSearchTools::GetAllThingsInRoughArea<CThing, std::vector<CThing*>, ShotCollisionFilter>(
    const C2DBoxI&, const ShotCollisionFilter&, std::vector<CThing*>&) const;
