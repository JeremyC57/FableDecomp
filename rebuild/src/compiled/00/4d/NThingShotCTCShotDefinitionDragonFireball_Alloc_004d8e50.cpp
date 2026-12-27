// NThingShot::CTCShotDefinitionDragonFireball::Alloc(CThing& thing) -- the class's factory: a new CTCShotDefinitionDragonFireball with its constructor 0x004D5575,
//   returned as CTCBase
// Leaf: ?Alloc@CTCShotDefinitionDragonFireball@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe 0x004D8E50, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionDragonFireball::CTCShotDefinitionDragonFireball 0x004D5575.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionDragonFireball.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionDragonFireball::Alloc(CThing& thing)
{
    return new CTCShotDefinitionDragonFireball(thing);
}
