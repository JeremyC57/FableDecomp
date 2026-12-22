// Leaf: ?IsRunnable@CAIStateGroup_MinionWatchFires@@UAE_NXZ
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
