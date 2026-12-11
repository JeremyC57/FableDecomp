// Leaf: ?IsPlayerExtendedLineOfSight@CTCPerceiveThing@@QBE_NXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_PLAYER_SIGHT_PAIR_PASS32
#define FABLE_RETAIL_THING_TYPE_IDS
#include "engine/CThing.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CThingManager.h"

bool CTCPerceiveThing::IsPlayerExtendedLineOfSight() const
{
    return GetPerceivedThing() && GetPerceivedThing()->GetType() == THING_TYPE_PLAYER_CREATURE
           && IsThingExtendedLineOfSight();
}
