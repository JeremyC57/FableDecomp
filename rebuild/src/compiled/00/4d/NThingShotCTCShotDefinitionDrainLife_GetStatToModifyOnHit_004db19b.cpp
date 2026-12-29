// NThingShot::CTCShotDefinitionDrainLife::GetStatToModifyOnHit(EHeroExperienceStatCategory& category) -- false: a hit gives no experience
// Leaf: ?GetStatToModifyOnHit@CTCShotDefinitionDrainLife@NThingShot@@UAE_NAAW4EHeroExperienceStatCategory@@@Z
// Retail: Fable.exe 0x004DB19B, 5 bytes. Slot 30 of the class table 0x012403F4 (CTCShotDefinitionDrainLife).
// Name: Ego_r.pdb and FableWin.pdb.
// Size mode: 0x004DB19B is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionDrainLife.h"

bool NThingShot::CTCShotDefinitionDrainLife::GetStatToModifyOnHit(EHeroExperienceStatCategory&)
{
    return false;
}
