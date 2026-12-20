// 009395f0 CAIStateGroup_SitRoundCampfire::GetPNearCampfire
// Leaf: ?GetPNearCampfire@CAIStateGroup_SitRoundCampfire@@ABEPAVCThingObject@@XZ
// Option S unit (B3, 2026-12-20). Both PDBs list GetPNearCampfire (Ego_r 0x0095C9C0 / FableWin 0x02B7A690), CIsNearCampfireWithSpace::operator()
//   (Ego_r 0x0095CEA0 / FableWin 0x02B7A940; retail 0x00939A50) and CThingSearchTools::GetPBestLeafThing<CIsNearCampfireWithSpace,
//   CThingCompare_Nearest,CThingObject> (Ego_r 0x0095CF70 / FableWin 0x02B7A7E0; retail 0x00939AF0) in one object, so this row (the lowest address)
//   owns the unit and rows 0x00939A50 / 0x00939AF0 include it with no code of their own (the 0x0093AB70 / 0x0093B640 pattern).
// Port: the layout-alias local models and the strong input-reading stand-in of GetPBestLeafThing<...> are replaced by the shared headers.
// Why the bodies are visible: GetPNearCampfire's copy scheduling (the three C3DVector loads before the stores at +0x18 / +0x33) is retail's
//   only when the search template, the filter's operator() and CThingCompare_Nearest::operator()<CThingObject> all have bodies in the TU;
//   with the search template alone, or without the filter body, the stores interleave. The filter and comparator bodies are the
//   committed 0x0093AB70 unit's (inline + noinline, pick-any; the comparator's home 0x00916B10 is a pick-any explicit instantiation).
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_SIT_ROUND_CAMPFIRE_PASS27
#define FABLE_RETAIL_CISNEARCAMPFIREWITHSPACE_RANGE_SCOPE_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_INITIALISE_SUB
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGOBJECT_STATGETTYPE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY_MASK_PASS26
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_ACTIONPOINTFREE_PASS26
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#include "fable_string.h"
#include "engine/CThingObject.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_SitRoundCampfire.h"
#include "engine/CAIBrain.h"
#include "engine/GFSqr.h"
#include "engine/CIsNearCampfireWithSpace.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CThingSearchTools.h"
#include "engine/CTCUserActionPointBase.h"

template<> inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
CThingObject* CThingCompare_Nearest::operator()(CThingObject* first, CThingObject* second) const
{
    if (!first)
        return second;
    if (!second)
        return first;
    return (first->GetPos() - Pos).GetSquaredMagnitude() <
           (second->GetPos() - Pos).GetSquaredMagnitude() ? first : second;
}

#ifdef _MSC_VER
__declspec(noinline)
#endif
inline bool CIsNearCampfireWithSpace::operator()(const CThingObject& campfire) const
{
    if (campfire.HasProperty(0x4000UL) && (campfire.GetPos() - FromPos).GetSquaredMagnitude() <= DistanceSq) {
        const CTCSingleUserActionPoints* ptc_action_points;
        if (campfire.PeekTC(&ptc_action_points))
            return ptc_action_points->IsActionPointFree();
    }
    return false;
}

template bool CThingSearchTools::GetPBestLeafThing<CIsNearCampfireWithSpace,CThingCompare_Nearest,CThingObject>(
    const CIsNearCampfireWithSpace&,const CThingCompare_Nearest&,CThingObject**) const;

CThingObject* CAIStateGroup_SitRoundCampfire::GetPNearCampfire() const
{
    CThingObject* campfire = 0;
    CThingCompare_Nearest compare(GetCreature().GetPos());
    CIsNearCampfireWithSpace filter(22.0f, GetCreature().GetPos());
    PeekThingSearchTools().GetPBestLeafThing(filter, compare, &campfire);
    return campfire;
}
