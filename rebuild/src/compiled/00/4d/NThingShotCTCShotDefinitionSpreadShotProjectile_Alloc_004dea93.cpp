// NThingShot::CTCShotDefinitionSpreadShotProjectile::Alloc(CThing& thing) -- the class's factory: a new CTCShotDefinitionSpreadShotProjectile with its constructor
//   0x004DCA3A, returned as CTCBase
// Leaf: ?Alloc@CTCShotDefinitionSpreadShotProjectile@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe 0x004DEA93, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionSpreadShotProjectile::CTCShotDefinitionSpreadShotProjectile 0x004DCA3A.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionSpreadShotProjectile.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionSpreadShotProjectile::Alloc(CThing& thing)
{
    return new CTCShotDefinitionSpreadShotProjectile(thing);
}
