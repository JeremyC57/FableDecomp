// NThingShot::CTCShotDefinitionProjectile::CTCShotDefinitionProjectile(CThing& thing) -- the base's constructor, then the class's own table and an empty primitive handle
// Leaf: ??0CTCShotDefinitionProjectile@NThingShot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x004DC991, 49 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionBase::CTCShotDefinitionBase 0x007BF460, CBaseClass::CBaseClass 0x0099A2D0.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29   // the handle constructor is expanded here
#include "engine/NThingShot_CTCShotDefinitionProjectilePredictive.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionProjectile::CTCShotDefinitionProjectile(CThing& thing)
    : CTCShotDefinitionBase(thing)
{
}
