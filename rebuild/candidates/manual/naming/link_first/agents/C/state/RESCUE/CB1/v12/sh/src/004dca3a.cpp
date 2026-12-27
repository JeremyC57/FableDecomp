// NThingShot::CTCShotDefinitionSpreadShotProjectile::CTCShotDefinitionSpreadShotProjectile(CThing& thing) -- the base's constructor, then the class's own table
// Leaf: ??0CTCShotDefinitionSpreadShotProjectile@NThingShot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x004DCA3A, 24 bytes.
// Name: FableWin.pdb (the name list of one PDB).
// Calls: NThingShot::CTCShotDefinitionProjectile::CTCShotDefinitionProjectile 0x004DC991.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionSpreadShotProjectile.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionSpreadShotProjectile::CTCShotDefinitionSpreadShotProjectile(CThing& thing)
    : CTCShotDefinitionProjectile(thing)
{
}
