// CTCHeroExperience::OnCreate() -- takes the experience definition of the thing and, for a creature, its combat definition
// Leaf: ?OnCreate@CTCHeroExperience@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D6EE0, 115 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Slot 4 of the class table 0x0125F6C4. Calls: CDefClassBase::GetSubDef<CHeroExperienceDef> 0x006DAA90, CThingCreatureBase::GetPHeroCombatDef 0x00663340.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEROCOMBATDEF
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CHeroExperienceDef.h"

void CTCHeroExperience::OnCreate()
{
    GetParentThing().PeekBaseDef().GetSubDef(&PDef);
    if (GetParentThing().GetTypeFlags() & 8)
        PHeroCombatDef = static_cast<CThingCreatureBase&>(GetParentThing()).GetPHeroCombatDef();
}
