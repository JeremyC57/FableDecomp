// Leaf: ?Alloc@CTCShotDefinitionFireballSpell@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionFireballSpell.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionFireballSpell::Alloc(CThing& thing)
{
    return new CTCShotDefinitionFireballSpell(thing);
}
