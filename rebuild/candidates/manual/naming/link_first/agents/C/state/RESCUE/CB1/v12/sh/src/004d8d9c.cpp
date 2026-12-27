// NThingShot::CTCShotDefinitionThrow::Alloc(CThing& thing) -- the class's factory: a new CTCShotDefinitionThrow with its constructor 0x004D545A, returned as CTCBase
// Leaf: ?Alloc@CTCShotDefinitionThrow@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe 0x004D8D9C, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionThrow::CTCShotDefinitionThrow 0x004D545A.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionThrowPredictive.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionThrow::Alloc(CThing& thing)
{
    return new CTCShotDefinitionThrow(thing);
}
