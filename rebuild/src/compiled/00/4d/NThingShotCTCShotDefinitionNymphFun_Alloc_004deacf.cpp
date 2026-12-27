// NThingShot::CTCShotDefinitionNymphFun::Alloc(CThing& thing) -- the class's factory: a new CTCShotDefinitionNymphFun with its constructor 0x004DCA62, returned as
//   CTCBase
// Leaf: ?Alloc@CTCShotDefinitionNymphFun@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe 0x004DEACF, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionNymphFun::CTCShotDefinitionNymphFun 0x004DCA62.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionNymphFun.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionNymphFun::Alloc(CThing& thing)
{
    return new CTCShotDefinitionNymphFun(thing);
}
