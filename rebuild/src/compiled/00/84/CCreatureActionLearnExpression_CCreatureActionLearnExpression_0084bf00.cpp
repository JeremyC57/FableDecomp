// Leaf: ??0CCreatureAction_LearnExpression@@QAE@ABV0@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#include "engine/CCreatureAction_LearnExpression.h"

CCreatureAction_LearnExpression::CCreatureAction_LearnExpression(const CCreatureAction_LearnExpression& other)
    : CCreatureActionBase(other),
      PPlayerCreature(other.PPlayerCreature),
      PLearnFromThing(other.PLearnFromThing)
{
}

CCreatureActionBase* CCreatureAction_LearnExpression::Clone() const
{
    return new CCreatureAction_LearnExpression(*this);
}
