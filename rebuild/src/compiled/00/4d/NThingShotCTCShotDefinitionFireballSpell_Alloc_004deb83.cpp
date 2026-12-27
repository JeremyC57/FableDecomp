// NThingShot::CTCShotDefinitionFireballSpell::Alloc(CThing& thing) -- the class's factory: a new CTCShotDefinitionFireballSpell with its constructor 0x004DCAE9,
//   returned as CTCBase
// Leaf: ?Alloc@CTCShotDefinitionFireballSpell@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe 0x004DEB83, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionFireballSpell::CTCShotDefinitionFireballSpell 0x004DCAE9.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionFireballSpell.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionFireballSpell::Alloc(CThing& thing)
{
    return new CTCShotDefinitionFireballSpell(thing);
}
