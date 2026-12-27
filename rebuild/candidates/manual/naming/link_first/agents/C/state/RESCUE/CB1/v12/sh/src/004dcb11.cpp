// NThingShot::CTCShotDefinitionFireballSpell::GetStatToModifyOnHit(EHeroExperienceStatCategory& category) -- a hit gives experience of the will category
// Leaf: ?GetStatToModifyOnHit@CTCShotDefinitionFireballSpell@NThingShot@@UAE_NAAW4EHeroExperienceStatCategory@@@Z
// Retail: Fable.exe 0x004DCB11, 15 bytes. Slot 30 of the class table 0x01241064 (CTCShotDefinitionFireballSpell).
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionFireballSpell.h"

#pragma optimize("s", on)
bool NThingShot::CTCShotDefinitionFireballSpell::GetStatToModifyOnHit(EHeroExperienceStatCategory& category)
{
    category = HERO_STAT_WILL;
    return true;
}
