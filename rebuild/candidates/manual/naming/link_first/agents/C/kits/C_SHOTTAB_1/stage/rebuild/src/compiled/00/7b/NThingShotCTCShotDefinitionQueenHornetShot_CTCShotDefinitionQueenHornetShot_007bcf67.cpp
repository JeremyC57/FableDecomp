// NThingShot::CTCShotDefinitionQueenHornetShot::CTCShotDefinitionQueenHornetShot(CThing& thing) -- the base's constructor, then the class's own table
// Leaf: ??0CTCShotDefinitionQueenHornetShot@NThingShot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x007BCF67, 24 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionSpreadShotProjectile::CTCShotDefinitionSpreadShotProjectile 0x004DCA3A.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionSpreadShotProjectile.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionQueenHornetShot::CTCShotDefinitionQueenHornetShot(CThing& thing)
    : CTCShotDefinitionSpreadShotProjectile(thing)
{
}
