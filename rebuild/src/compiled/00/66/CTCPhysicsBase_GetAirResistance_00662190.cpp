// CThingCreatureBase::GetDamageMeleeUnarmed() const -- the damage of the creature definition
// Leaf: ?GetDamageMeleeUnarmed@CThingCreatureBase@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00662190.
#define FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETDAMAGEMELEEUNARMED_ONE
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"

float CThingCreatureBase::GetDamageMeleeUnarmed() const
{
    return PDef->Damage;
}
