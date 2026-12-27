// NThingShot::CTCShotDefinitionFireballSpell::CTCShotDefinitionFireballSpell(CThing& thing) -- the base's constructor, then the class's own table
// Leaf: ??0CTCShotDefinitionFireballSpell@NThingShot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x004DCAE9, 24 bytes.
// Name: FableWin.pdb (the name list of one PDB).
// Calls: NThingShot::CTCShotDefinitionProjectile::CTCShotDefinitionProjectile 0x004DC991.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionFireballSpell.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionFireballSpell::CTCShotDefinitionFireballSpell(CThing& thing)
    : CTCShotDefinitionProjectile(thing)
{
}
