// NThingShot::CTCShotDefinitionNymphFun::CTCShotDefinitionNymphFun(CThing& thing) -- the projectile's constructor, then the class's own table; no trap created yet
// Leaf: ??0CTCShotDefinitionNymphFun@NThingShot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x004DCA62, 31 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionProjectile::CTCShotDefinitionProjectile 0x004DC991.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionNymphFun.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionNymphFun::CTCShotDefinitionNymphFun(CThing& thing)
    : CTCShotDefinitionProjectile(thing), TrapCreated(false)
{
}
