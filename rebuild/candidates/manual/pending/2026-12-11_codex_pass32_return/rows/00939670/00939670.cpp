// Leaf: ?IsRunnable@CAIStateGroup_SitRoundCampfire@@UAE_NXZ
// Flags: /Os
// Fidelity: scaffolding, not retail. As in nearby GoToWell (00935C40), the object-pointer
// constructor and its compiler-generated deleting destructor use their size-optimized owner modes.
// The ordinary leaf and six other measured copies retain their speed-mode code.
#define FABLE_RETAIL_SIT_ROUND_CAMPFIRE_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_CURFEW
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29
#ifdef _MSC_VER
#pragma optimize("t",on)
#endif
#include "engine/CThingObject.h"
#ifdef _MSC_VER
#pragma optimize("t",on)
#endif
#include "engine/CThingAICreature.h"
#include "fable_string.h"
#include "engine/CAIStateGroup_SitRoundCampfire.h"
#include "engine/CAIBrain.h"
#include "engine/CTCIdleScheduler.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/ThingAlive.h"

bool CAIStateGroup_SitRoundCampfire::IsRunnable()
{
    if (GetCreature().HasTC(TCI_BANDIT))
        return false;
    CTCIdleScheduler* scheduler;
    if (GetCreature().GetTC(&scheduler) && !scheduler->IsPreferredIdle(this))
        return false;
    const CTCVillageMember* ptc_village_mem;
    if (GetCreature().GetTC(&ptc_village_mem) && ptc_village_mem->GetPVillage()
        && !ptc_village_mem->GetPVillage()->IsSociableTime())
        return false;

    GotSeatPos = false;
    Sitting = false;
    SeatPosIndex = -1;
    PCampfire = 0;
    PCampfire = GetPNearCampfire();
    return IS_THING_ALIVE(PCampfire);
}
