// Leaf: ??0CCreatureAction_GiveItemToThing@@QAE@ABV0@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26
#include "engine/CCreatureAction_GiveItemToThing.h"

CCreatureAction_GiveItemToThing::CCreatureAction_GiveItemToThing(const CCreatureAction_GiveItemToThing& other)
    : CCreatureActionBase(other),
      PReceivingThing(other.PReceivingThing),
      PItemBeingGiven(other.PItemBeingGiven)
{
}

CCreatureActionBase* CCreatureAction_GiveItemToThing::Clone() const
{
    return new CCreatureAction_GiveItemToThing(*this);
}
