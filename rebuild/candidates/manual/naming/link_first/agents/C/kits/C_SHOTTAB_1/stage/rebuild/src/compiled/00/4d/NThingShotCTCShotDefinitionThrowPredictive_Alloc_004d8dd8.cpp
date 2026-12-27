// NThingShot::CTCShotDefinitionThrowPredictive::Alloc(CThing& thing) -- the class's factory: a new CTCShotDefinitionThrowPredictive with its constructor 0x004D54B2,
//   returned as CTCBase
// Leaf: ?Alloc@CTCShotDefinitionThrowPredictive@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe 0x004D8DD8, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionThrowPredictive::CTCShotDefinitionThrowPredictive 0x004D54B2.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionThrowPredictive.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionThrowPredictive::Alloc(CThing& thing)
{
    return new CTCShotDefinitionThrowPredictive(thing);
}
