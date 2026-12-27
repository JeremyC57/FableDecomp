// NThingShot::CTCShotDefinitionDrainLife::GetStatToModifyOnHit(EHeroExperienceStatCategory& category) -- false: a hit gives no experience
// Leaf: ?GetStatToModifyOnHit@CTCShotDefinitionDrainLife@NThingShot@@UAE_NAAW4EHeroExperienceStatCategory@@@Z
// Retail: Fable.exe 0x004DB19B, 5 bytes. Slot 30 of the class table 0x012403F4 (CTCShotDefinitionDrainLife).
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionDrainLife.h"

bool NThingShot::CTCShotDefinitionDrainLife::GetStatToModifyOnHit(EHeroExperienceStatCategory&)
{
    return false;
}
