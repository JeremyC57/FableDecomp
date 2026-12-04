// Leaf: ??0CCreatureAction_ShowItemToThing@@QAE@ABV0@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#include "engine/CCreatureAction_ShowItemToThing.h"

CCreatureAction_ShowItemToThing::CCreatureAction_ShowItemToThing(const CCreatureAction_ShowItemToThing& other)
    : CCreatureActionBase(other),
      PReceivingThing(other.PReceivingThing),
      PItemBeingShown(other.PItemBeingShown)
{
}

CCreatureActionBase* CCreatureAction_ShowItemToThing::Clone() const
{
    return new CCreatureAction_ShowItemToThing(*this);
}
