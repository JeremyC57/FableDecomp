// Leaf: ?GetDistantPos@CAIStateGroup_JackOfBladesBase@@IAEXAAVC3DVector@@@Z
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE
#define FABLE_RETAIL_JACK_DISTANT_POS_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_GFFASTONEOVERSQRT_HOST_BITS_PASS23
#define FABLE_RETAIL_GFFASTONEOVERSQRT_NEWTON_GROUPED
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_JackOfBladesBase.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"

void CAIStateGroup_JackOfBladesBase::GetDistantPos(C3DVector& rush_to_pos)
{
    C3DVector centre_pos;
    if (IS_THING_ALIVE(PArenaCentre)) {
        centre_pos = PArenaCentre->GetPos();
        C3DVector direction = centre_pos - GetCreature().GetPos();
        direction.Normalise();
        direction.RotateXY(0.125f);
        rush_to_pos = centre_pos + direction * 20.0f;
    } else {
        centre_pos = GetCreature().GetPos();
    }
}
