// NThingShot::CTCShotDefinitionProjectilePredictive::CTCShotDefinitionProjectilePredictive(CThing& thing) -- the base's constructor, then the class's own table
// Leaf: ??0CTCShotDefinitionProjectilePredictive@NThingShot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x004DCA91, 24 bytes.
// Name: FableWin.pdb (the name list of one PDB).
// Calls: NThingShot::CTCShotDefinitionProjectile::CTCShotDefinitionProjectile 0x004DC991.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionProjectilePredictive.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionProjectilePredictive::CTCShotDefinitionProjectilePredictive(CThing& thing)
    : CTCShotDefinitionProjectile(thing)
{
}
