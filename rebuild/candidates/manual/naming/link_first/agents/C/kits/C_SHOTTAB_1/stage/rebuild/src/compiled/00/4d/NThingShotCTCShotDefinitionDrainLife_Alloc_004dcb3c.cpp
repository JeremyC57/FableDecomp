// NThingShot::CTCShotDefinitionDrainLife::Alloc(CThing& thing) -- the class's factory: a new CTCShotDefinitionDrainLife with its constructor 0x004DB15E, returned as
//   CTCBase
// Leaf: ?Alloc@CTCShotDefinitionDrainLife@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe 0x004DCB3C, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionDrainLife::CTCShotDefinitionDrainLife 0x004DB15E.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionDrainLife.h"

#pragma optimize("s", on)
CTCBase* __fastcall NThingShot::CTCShotDefinitionDrainLife::Alloc(CThing& thing)
{
    return new CTCShotDefinitionDrainLife(thing);
}
