// CAIStateGroup_MinionWatchFires::IsRunnable() -- runnable when the idle scheduler (if any) prefers this group and a burning building lies within the creature's sight range.
// Leaf: ?IsRunnable@CAIStateGroup_MinionWatchFires@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00936210, length 448 bytes (+ int3 padding). Vtable slot 11.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface: 0xd3 idle scheduler = bit 19 of +0x38, 0x34
// perceive-thing = bit 20 of +0x24), CTCIdleScheduler::IsPreferredIdle @ 0x00801BE0, CTCPerceiveThing::GetSightRadius
// @ 0x007448F0, CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor @ 0x00A01B10/0x00A01B90/0x00A01B50/0x00A01C10
// (CIntelligentPointer<CThingBuilding> vtable 0x01244344), CThing::GetPos @ 0x004C73D0 (twice),
// CAIStateGroupBase::PeekThingSearchTools @ 0x008FD000, CThingSearchTools::GetPBestLeafThing<CFilter_Bind2<filter,
// CThingFilter_In2DRange>, CThingCompare_Nearest, CThingBuilding> @ 0x00936070 (same TU; the manifest's In2DRange /
// IsValidAttackTargetForCreature label is propagated -- the first filter is the empty building-on-fire test 0x006A8A80).
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
#define FABLE_RETAIL_CAISTATEGROUP_MINIONWATCHFIRES_ISRUNNABLE
#define FABLE_RETAIL_MINIONWATCHFIRES_UPDATE_PASS26
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_GETSIGHTRADIUS
#define FABLE_RETAIL_THINGFILTERS_AND
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CVECTORMAP_INLINE_CONST_LOWERBOUND
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CAIStateGroup_MinionWatchFires.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/CThingFilter_IsOnFire.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingSearchTools.h"
#include "engine/CTCIdleScheduler.h"

bool CAIStateGroup_MinionWatchFires::IsRunnable()
{
    CTCIdleScheduler* ptc_idle_scheduler;
    if (GetCreature().GetTC(&ptc_idle_scheduler)) {
        if (!ptc_idle_scheduler->IsPreferredIdle(this))
            return false;
    }
    CTCPerceiveThing* ptc_perceive;
    if (GetCreature().GetTC(&ptc_perceive)) {
        CThingBuilding* pbuilding = 0;
        PBuildingOnFire = CIntelligentPointer<CThingBuilding>(0);
        float radius = ptc_perceive->GetSightRadius();
        if (PeekThingSearchTools().GetPBestLeafThing(GFFilter_Bind2(CThingFilter_IsOnFire(), CThingFilter_In2DRange(GetCreature().GetPos(), radius)),
                CThingCompare_Nearest(GetCreature().GetPos()), &pbuilding)) {
            PBuildingOnFire = CIntelligentPointer<CThingBuilding>(pbuilding);
            if (IS_THING_ALIVE(PBuildingOnFire))
                return true;
        }
    }
    return false;
}
