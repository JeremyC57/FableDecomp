// Leaf: ?SetAsGivingHeroStatChangesOnBeingHit@CThingGameObject@@QAEX_N@Z
// Layout: retail STLport 4.6 container sizes put the PDB member on these bytes; renamed `flags` -> `GiveHeroStatChangesOnBeingHitOverrideSet[0]`.
#define FABLE_RETAIL_CTHINGGAMEOBJECT_HPORT_008389C0
#include "engine/CThingGameObject.h"  // retyped onto the PDB layout; byte parity re-verified

void CThingGameObject::SetAsGivingHeroStatChangesOnBeingHit(bool value)
{
    GiveHeroStatChangesOnBeingHitOverrideSet[0] = (unsigned char)((((value & 1) | 2) << 2) | (GiveHeroStatChangesOnBeingHitOverrideSet[0] & 0xfb));
}
