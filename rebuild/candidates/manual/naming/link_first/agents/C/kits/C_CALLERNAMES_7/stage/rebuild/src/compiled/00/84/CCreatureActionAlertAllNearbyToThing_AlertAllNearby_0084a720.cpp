// CCreatureAction_AlertAllNearbyToThing::AlertAllNearby(const CThingSearchTools&, const CThing& perceived, CThingCreatureBase& alerter, float radius) -- every perceiver in the alerter's square neighbourhood that is perceiving the thing (other than the alerter) becomes indirectly aware of it
// Leaf: ?AlertAllNearby@CCreatureAction_AlertAllNearbyToThing@@SIXABVCThingSearchTools@@ABVCThing@@AAVCThingCreatureBase@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084A720, 188 bytes (`ret 8`: static `__fastcall`, tools in ecx, the perceived thing in edx, the
//   alerter and the radius on the stack). Name: Ego_r.pdb; its only caller is PerformAction 0x0084A7E0.
// Callees: CThing::GetPos 0x004C73D0, __ftol2 0x00BFEA70 (x, y, radius), CThingSearchTools::GetAllTCsInRoughArea<CTCPerceiveThing, ..> 0x0084BA50,
//   std::for_each 0x0084AD60 (`__fastcall`, the functor returned by hidden pointer) with SetAsIndirectlyAwareOfPerceivedThing 0x007449E0, free 0x00BFEA14.
// Layout (Ego_r.pdb): the two filters are one pointer each, CFilter_Bind2 holds two filter pointers, C2DBoxI two C2DCoordI corners.
// Shape: GetAllTCsInRoughArea's body comes from the shared header and is visible, so VC7.1 sees that the vector's address does not escape and keeps
//   its storage pointer in esi across for_each. The filters are temporaries of the search call, homed in the dead argument slots.
#define FABLE_RETAIL_STLP_MEM_FUN_PTR
#define FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_TCSINROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_TCSINROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_CTHINGFILTER_ISPERCEIVINGTHING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#include "engine/C2DExtentsI.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_IsPerceivingThing.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CThingCreatureBase.h"
#include "stlport/fable_algorithm.h"                    // for_each, declaration only (0x0084AD60)

class CCreatureAction_AlertAllNearbyToThing { public:
    static void __fastcall AlertAllNearby(const CThingSearchTools& tools, const CThing& perceived, CThingCreatureBase& alerter,
                                          float radius);
};

void __fastcall CCreatureAction_AlertAllNearbyToThing::AlertAllNearby(const CThingSearchTools& tools, const CThing& perceived,
                                                                       CThingCreatureBase& alerter, float radius)
{
    std::vector<CTCPerceiveThing*> perceivers;
    const C3DVector& position = alerter.GetPos();
    long x = (long)position.X;
    long y = (long)position.Y;
    C2DBoxI area(C2DCoordI(x, y), (long)radius);
    tools.GetAllTCsInRoughArea<CTCPerceiveThing>(area, CFilter_Bind2<CThingFilter_IsPerceivingThing, CThingFilter_IsNot>(
        CThingFilter_IsPerceivingThing(perceived), CThingFilter_IsNot(alerter)), perceivers);
    std::for_each(perceivers.begin(), perceivers.end(), std::mem_fun(&CTCPerceiveThing::SetAsIndirectlyAwareOfPerceivedThing));
}
