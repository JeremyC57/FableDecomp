// CTCHeroRangedAttacks::OnCreate() -- keeps the thing as a creature and takes its combat definition
// Leaf: ?OnCreate@CTCHeroRangedAttacks@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00789C20, 97 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Slot 4 of the class table 0x0126BAF4. Calls: CThingCreatureBase::GetPHeroCombatDef 0x00663340.
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEROCOMBATDEF
#include "engine/CThingCreatureBase.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/CHeroCombatDef.h"

void CTCHeroRangedAttacks::OnCreate()
{
    PParentCreature = static_cast<CThingCreatureBase*>(&GetParentThing());
    PHeroCombatDef = PParentCreature->GetPHeroCombatDef();
}
