// NThingShot::CTCShotDefinitionProjectilePredictive::Alloc(CThing& thing) -- the class's factory: a new CTCShotDefinitionProjectilePredictive with its constructor
//   0x004DCA91, returned as CTCBase
// Leaf: ?Alloc@CTCShotDefinitionProjectilePredictive@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe 0x004DEB0B, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionProjectilePredictive::CTCShotDefinitionProjectilePredictive 0x004DCA91.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionProjectilePredictive.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionProjectilePredictive::Alloc(CThing& thing)
{
    return new CTCShotDefinitionProjectilePredictive(thing);
}
