// NThingShot::CTCShotDefinitionFireballSpell::GetStatToModifyOnHit(EHeroExperienceStatCategory&) -- a fireball hit trains Will
// Leaf: ?GetStatToModifyOnHit@CTCShotDefinitionFireballSpell@NThingShot@@UAE_NAAW4EHeroExperienceStatCategory@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DCB11, thiscall, `ret 4`.
// Identity (agentFAM03 proof, re-verified by agentFAM05): slot 30 of NThingShot::CTCShotDefinitionFireballSpell's vtable 0x01241064 (the slot holds this body in 1 vtable(s), owner NThingShot::CTCShotDefinitionFireballSpell); the Xbox 360 Test PDB virtual order (third source) aligned on 25 TLC-named slots of that vtable puts GetStatToModifyOnHit(EHeroExperienceStatCategory &) at this slot [gap kind GS]; Ego_r/FableWin name set: ?GetStatToModifyOnHit@CTCShotDefinitionFireballSpell@NThingShot@@UAE_NAAW4EHeroExperienceStatCategory@@@Z; `ret` matches the signature.
// Was: NThingShot::CTCShotDefinitionFireballSpell::vfunc_30 (rebuild/src/compiled/00/4d/unattributed_vfunc30_004dcb11.cpp).
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionFireballSpell.h"

#pragma optimize("s", on)
bool NThingShot::CTCShotDefinitionFireballSpell::GetStatToModifyOnHit(EHeroExperienceStatCategory& category)
{
    category = HERO_STAT_WILL;
    return true;
}
