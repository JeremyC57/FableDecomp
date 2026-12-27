// NThingShot::CTCShotDefinitionTearInGround::Alloc(CThing& thing) -- the class's factory: a new CTCShotDefinitionTearInGround with its constructor 0x004D5500,
//   returned as CTCBase
// Leaf: ?Alloc@CTCShotDefinitionTearInGround@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe 0x004D8E14, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionTearInGround::CTCShotDefinitionTearInGround 0x004D5500.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionTearInGround.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionTearInGround::Alloc(CThing& thing)
{
    return new CTCShotDefinitionTearInGround(thing);
}
