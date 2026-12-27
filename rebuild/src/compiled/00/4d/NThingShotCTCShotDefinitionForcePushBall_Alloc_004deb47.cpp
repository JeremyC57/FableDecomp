// NThingShot::CTCShotDefinitionForcePushBall::Alloc(CThing& thing) -- the class's factory: a new CTCShotDefinitionForcePushBall with its constructor 0x004DCAB9,
//   returned as CTCBase
// Leaf: ?Alloc@CTCShotDefinitionForcePushBall@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe 0x004DEB47, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionForcePushBall::CTCShotDefinitionForcePushBall 0x004DCAB9.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionForcePushBall.h"

#pragma optimize("s", on)
CTCBase* __fastcall NThingShot::CTCShotDefinitionForcePushBall::Alloc(CThing& thing)
{
    return new CTCShotDefinitionForcePushBall(thing);
}
