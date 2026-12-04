// Leaf: ??0CCreatureAction_Drink@@QAE@ABV0@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#include "engine/CCreatureAction_Drink.h"

CCreatureAction_Drink::CCreatureAction_Drink(const CCreatureAction_Drink& other)
    : CCreatureActionBase(other),
      PThingToDrink(other.PThingToDrink),
      PThingPreviouslyCarrying(other.PThingPreviouslyCarrying)
{
}

CCreatureActionBase* CCreatureAction_Drink::Clone() const
{
    return new CCreatureAction_Drink(*this);
}
