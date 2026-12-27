// NThingShot::CTCShotDefinitionQueenHornetShot::Alloc(CThing& thing) -- the class's factory: a new CTCShotDefinitionQueenHornetShot with its constructor 0x007BCF67,
//   returned as CTCBase
// Leaf: ?Alloc@CTCShotDefinitionQueenHornetShot@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe 0x004D5414, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionQueenHornetShot::CTCShotDefinitionQueenHornetShot 0x007BCF67.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionSpreadShotProjectile.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionQueenHornetShot::Alloc(CThing& thing)
{
    return new CTCShotDefinitionQueenHornetShot(thing);
}
