// NThingShot::CTCShotDefinitionMultiArrow::Alloc(CThing& thing) -- the class's factory: a new CTCShotDefinitionMultiArrow with its constructor 0x007BBC65, returned
//   as CTCBase
// Leaf: ?Alloc@CTCShotDefinitionMultiArrow@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe 0x004D53BB, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionMultiArrow::CTCShotDefinitionMultiArrow 0x007BBC65.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"

#pragma optimize("s", on)
CTCBase* __fastcall NThingShot::CTCShotDefinitionMultiArrow::Alloc(CThing& thing)
{
    return new CTCShotDefinitionMultiArrow(thing);
}
