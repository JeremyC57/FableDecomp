// NThingShot::CTCShotDefinitionBase::GetStatToModifyOnHit(EHeroExperienceStatCategory&) -- a shot trains stat category 1; returns true
// Leaf: ?GetStatToModifyOnHit@CTCShotDefinitionBase@NThingShot@@UAE_NAAW4EHeroExperienceStatCategory@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D5476, 12 bytes, thiscall; slot 30 of 12 class tables of the shot definitions.
// Name: Ego_r.pdb and FableWin.pdb. Was named after CTCShotDefinitionThrow, whose table 0x0123CDC4 holds the inherited function.
// Overrides: CTCShotDefinitionDrainLife (0x004DB19B) returns false, the fireball (0x004DCB11) stores 2.
// Shape: the constant 1 is built once (`xor eax,eax ; inc eax`) and serves as the stored category and as `true` in al.
#pragma optimize("s", on)   // a size-optimised unit
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#include "engine/ETCInterfaceType.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"

bool NThingShot::CTCShotDefinitionBase::GetStatToModifyOnHit(EHeroExperienceStatCategory& category)
{
    category = (EHeroExperienceStatCategory)1;
    return true;
}
