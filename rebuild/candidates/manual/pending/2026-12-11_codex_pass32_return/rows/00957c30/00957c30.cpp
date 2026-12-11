// Leaf: ?IsRunnable@CAIStateGroup_MinionBehaviourCrowdBase@@UAE_NXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_AWARENESS_SIZE_OWNER_PASS32
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_HERO_PODIUM_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENT_ORIGINATOR_ORIGINAL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_STLP_LIST
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionBehaviourCrowdBase.h"
#include "engine/CTCHeroPodium.h"
#include "engine/CWorld.h"
#include "engine/EMessageEventType.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/ThingAlive.h"

bool CAIStateGroup_MinionBehaviourCrowdBase::IsRunnable()
{
    CTCPerceiveThing* ptc_perceive;
    GetCreature().GetTC(&ptc_perceive);
    const CThing* pcrowd_thing = ptc_perceive->GetPerceivedThing();
    if (pcrowd_thing) {
        bool near_podium = false;
        const CMessageEvent* pevent = GetWorld().GetMessageEventManager().FindMostRecentMessage(
            CMessageEventFilter_IsOfType(MESSAGE_EVENT_HERO_PODIUM));
        near_podium = pevent != 0;
        bool aware_of_hero = ptc_perceive->IsAwareOfThing() && ptc_perceive->IsAwarenessOfThingDirect()
                            && ptc_perceive->IsThingLineOfSight();
        if (aware_of_hero && IsRunnableLeaf() && near_podium) {
            PCrowdThing = pcrowd_thing;
            if (!IsPartOfCrowd) {
                CThing* originator = pevent->GetPOriginator<CThing>();
                if (!IS_THING_ALIVE(originator))
                    return false;
                CTCHeroPodium* ptc_hero_podium = 0;
                originator->GetTC(&ptc_hero_podium);
                if (ptc_hero_podium->GetCrowdPos(GetCreature().GetPos(), DesignatedCrowdPosition)) {
                    IsPartOfCrowd = true;
                    return true;
                }
            } else {
                return true;
            }
        }
    }
    return false;
}

#include "engine/CTCPerceiveThing_AwarenessSize.h"
