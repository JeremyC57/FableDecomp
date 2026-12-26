// CAIStateGroup_CreatureRangedCombat2::InitStateGroup(const CWorld&, CThingAICreature&) -- no strafe added yet
// Leaf: ?InitStateGroup@CAIStateGroup_CreatureRangedCombat2@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0091E970, 7 bytes, thiscall, `ret 8`; slot 13 of the class table 0x0128C814. Name and access: Ego_r.pdb and FableWin.pdb.
// Class (account C, 2026-12-26): engine/CAIStateGroup_CreatureRangedCombat2.h, in place of a stand-in function or class.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CREATURE_RANGED_COMBAT2_PASS27
#include "engine/CAIStateGroup_CreatureRangedCombat2.h"

void CAIStateGroup_CreatureRangedCombat2::InitStateGroup(const CWorld&, CThingAICreature&)
{
    AddedStrafe = false;
}
