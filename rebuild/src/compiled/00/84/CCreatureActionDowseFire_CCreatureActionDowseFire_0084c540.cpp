// Leaf: ??0CCreatureAction_DowseFire@@QAE@ABV0@@Z
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32      // 0x004D6931: ??_G of CIntelligentPointer<CThingAICreature> is size code
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTION_DOWSEFIRE_VIRTUAL_MODEL
#include "engine/CCreatureAction_DowseFire.h"

CCreatureAction_DowseFire::CCreatureAction_DowseFire(const CCreatureAction_DowseFire& other)
    : CCreatureActionBase(other),
      PAICreature(other.PAICreature),
      PBuilding(other.PBuilding),
      FireNumber(other.FireNumber)
{
}

CCreatureActionBase* CCreatureAction_DowseFire::Clone() const
{
    return new CCreatureAction_DowseFire(*this);
}
