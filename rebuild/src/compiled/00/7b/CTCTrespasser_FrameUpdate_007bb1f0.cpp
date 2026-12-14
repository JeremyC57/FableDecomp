// Flags: /O2 /Oy /W3
// Leaf: ?FrameUpdate@CTCTrespasser@@UAEXXZ
// Option S owner (tc_trespasser.obj): 0x007BADD0 GetDeedType, 0x007BB1F0 FrameUpdate, in retail address order.
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
#define FABLE_RETAIL_TRESPASSER_ACCESSORS
#define FABLE_RETAIL_UPDATE_CURFEW_PASS29
#ifdef _DEBUG
#include <cassert>
#endif
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_SIMPLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTRESPASSER
#define FABLE_RETAIL_CTCTRESPASSER_FRAMEUPDATE
#define FABLE_RETAIL_CTCTRESPASSABLE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GETFRAMESPERSECOND
#define FABLE_RETAIL_CWORLD_OPINIONREACTIONMANAGER
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_ATTACHOPINIONSOURCE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CTCTrespasser.h"
#include "engine/CTCTrespassable.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/CWorld.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CThingSearchTools.h"
#include "engine/CMainGameComponent.h"
#include "engine/ThingAlive.h"

#include "engine/EOpinionDeedType.h"
#include "engine/EOpinionPostDeedType.h"

#include "engine/CThingFilter_HasBuildingAsHomeOrWork.h"

EOpinionDeedType CTCTrespasser::GetDeedType(long index) const
{
    switch (index) {
    case 0: return OPINION_DEED_TYPE_CRIME_TRESPASS_FIRST;
    case 1: return OPINION_DEED_TYPE_CRIME_TRESPASS_SECOND;
    case 2: return OPINION_DEED_TYPE_CRIME_TRESPASS_THIRD;
    }
    return OPINION_DEED_TYPE_NONE;
}

void CTCTrespasser::FrameUpdate()
{
    CTCVolumeContainmentTracker* ptc_volume_containment_tracker = 0;
    if (!ParentThing.GetTC(&ptc_volume_containment_tracker))
        return;
    CThing* thing_in = ptc_volume_containment_tracker->GetPThingInside();
    CTCTrespassable* trespassable = 0;
    bool state_changed = thing_in != TrespassingThing || (IS_THING_ALIVE(thing_in) && thing_in->GetTC(&trespassable)
                        && trespassable->GetTrespassable() && !trespassable->GetIsBeingTrespassedIn());
    if (state_changed) {
        LeavingRegion();
        CTCTrespassable* ptc_trespassable = 0;
        if (IS_THING_ALIVE(thing_in) && thing_in->GetTC(&ptc_trespassable)) {
            if (ptc_trespassable->GetTrespassable()) {
                ptc_trespassable->SetIsBeingTrespassedIn(true);
                PeekThingSearchTools().GetAllThings<CThingAICreature>
                    (CThingFilter_HasBuildingAsHomeOrWork(*thing_in), OccupantsOfCurrentTrespassingThing);
                FrameSomeoneWasInformedOfLastDeed = 0;
                AttachedOpinionSource = GetWorld().GetOpinionReactionManager().AttachOpinionSource(GetParentThing(), "OPINION_SOURCE_TRESPASSER", 0);
            } else {
#ifdef _DEBUG
                assert(InsideBuildingNotTrespassingDeedHandle == -1 && "A neutral trespass deed was posted but not removed before re-traspassing occured");
#endif
                CTCHeroOpinionDeedLog* ptc_deed_log = 0;
                if (ParentThing.GetTC(&ptc_deed_log))
                    InsideBuildingNotTrespassingDeedHandle = ptc_deed_log->PostDeed(
                        OPINION_DEED_TYPE_INDOORS_GREETING, GetParentThing().GetPos(), 0, 0, OPINION_POST_DEED_TYPE_WITNESSES, false, true, 0, false, 0);
            }
        }
    }
    TrespassingThing = CIntelligentPointer<CThing>(thing_in);
    CTCTrespassable* ptc_trespassable = 0;
    if (IS_THING_ALIVE(TrespassingThing) && TrespassingThing->GetTC(&ptc_trespassable) && ptc_trespassable->GetIsBeingTrespassedIn()) {
        long last_deed_handle_index = CurrentDeedHandleIndex - 1;
        bool there_is_no_last_deed = last_deed_handle_index < 0 || DeedHandles[last_deed_handle_index] == -1;
        if (CurrentDeedHandleIndex < 3) {
            if (!there_is_no_last_deed && OccupantsKnowOfDeedHandleIndex != last_deed_handle_index &&
                !SeeIfAnyOccupantsKnowAboutDeed(last_deed_handle_index, GetDeedType(last_deed_handle_index))) {
                if (TrespassingThing->HasTC(TCI_SHOP))
                    CurrentDeedHandleIndex = 3;
            } else if ((unsigned long)CWorld::GetFrame() - FrameSomeoneWasInformedOfLastDeed > (unsigned long)(CWorld::GetFramesPerSecond() * 5))
                ++CurrentDeedHandleIndex;
        }
        CTCHeroOpinionDeedLog* ptc_deed_log = 0;
        if (ParentThing.GetTC(&ptc_deed_log)) {
            for (long c1 = 0; c1 < CurrentDeedHandleIndex && c1 < 3; ++c1) {
                if (DeedHandles[c1] == -1)
                    DeedHandles[c1] = ptc_deed_log->PostDeed(GetDeedType(c1), ParentThing.GetPos(),
                         ptc_volume_containment_tracker->GetPThingInside(), 0, OPINION_POST_DEED_TYPE_WITNESSES, true, true, 0, false, 0);
            }
        }
    }
    if (!IS_THING_ALIVE(TrespassingThing) && CurrentDeedHandleIndex > 0) {
        long frames_between_forgetting_posting_deeds = CWorld::GetFramesPerSecond() * 10;
        if ((unsigned long)CWorld::GetFrame() - FramePlayerLeft > (unsigned long)frames_between_forgetting_posting_deeds) {
            --CurrentDeedHandleIndex;
            FramePlayerLeft += frames_between_forgetting_posting_deeds;
        }
    }
}

inline bool CThingFilter_HasBuildingAsHomeOrWork::operator()(const CThingAICreature& creature) const
{
    return creature.GetWorkBuilding() == &Building || creature.GetHomeBuilding() == &Building;
}

typedef std::list<CIntelligentPointer<CThingAICreature> > CreatureList;
template void CThingSearchTools::GetAllThings<CThingAICreature,CreatureList,CThingFilter_HasBuildingAsHomeOrWork>(
    const CThingFilter_HasBuildingAsHomeOrWork&, CreatureList&) const;

#define FABLE_RETAIL_POINTER_ACCESS_PASS33
#include "engine/CBaseIntelligentPointerAccess.h"
