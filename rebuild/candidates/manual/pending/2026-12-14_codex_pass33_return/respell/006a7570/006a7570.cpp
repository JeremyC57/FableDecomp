// Leaf: ??RCThingFilter_IsAICreatureWillingToAttack@@QBE_NABVCThingCreatureBase@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NCREATUREAI_WILLING_TO_ATTACK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NCreatureAI.h"
#include "engine/CThingFilter_IsAICreatureWillingToAttack.h"

bool CThingFilter_IsAICreatureWillingToAttack::operator()(const CThingCreatureBase& thing) const
{
    return NCreatureAI::IsWillingToAttackTarget(&SourceCreature, &thing);
}
