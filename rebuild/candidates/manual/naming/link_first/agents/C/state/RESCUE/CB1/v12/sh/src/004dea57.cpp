// NThingShot::CTCShotDefinitionProjectile::Alloc(CThing& thing) -- the class's factory: a new CTCShotDefinitionProjectile with its constructor 0x004DC991, returned
//   as CTCBase
// Leaf: ?Alloc@CTCShotDefinitionProjectile@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe 0x004DEA57, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionProjectile::CTCShotDefinitionProjectile 0x004DC991.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionProjectilePredictive.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionProjectile::Alloc(CThing& thing)
{
    return new CTCShotDefinitionProjectile(thing);
}
