// NThingShot::CTCShotDefinitionTearInGround::CTCShotDefinitionTearInGround(CThing& thing) -- the base's constructor, then the class's own table
// Leaf: ??0CTCShotDefinitionTearInGround@NThingShot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x004D5500, 24 bytes.
// Name: FableWin.pdb (the name list of one PDB).
// Calls: NThingShot::CTCShotDefinitionBase::CTCShotDefinitionBase 0x007BF460.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionTearInGround.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionTearInGround::CTCShotDefinitionTearInGround(CThing& thing)
    : CTCShotDefinitionBase(thing)
{
}
