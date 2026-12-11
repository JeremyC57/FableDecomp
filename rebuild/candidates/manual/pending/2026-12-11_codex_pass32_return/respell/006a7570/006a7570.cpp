// Leaf: ??RCThingFilter_IsAICreatureWillingToAttack@@QBE_NABVCThingCreatureBase@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_NCREATUREAI_WILLING_TO_ATTACK
#include "engine/CThingCreatureBase.h"
#include "engine/CThingFilter_IsAICreatureWillingToAttack.h"
#include "engine/NCreatureAI.h"

bool CThingFilter_IsAICreatureWillingToAttack::operator()(const CThingCreatureBase& test_thing) const
{
    return NCreatureAI::IsWillingToAttackTarget(&SourceCreature, &test_thing);
}
