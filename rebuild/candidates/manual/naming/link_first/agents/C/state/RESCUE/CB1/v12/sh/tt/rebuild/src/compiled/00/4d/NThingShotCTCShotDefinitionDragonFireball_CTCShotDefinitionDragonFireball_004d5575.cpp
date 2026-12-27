// NThingShot::CTCShotDefinitionDragonFireball::CTCShotDefinitionDragonFireball(CThing& thing) -- the base's constructor, then the class's own table
// Leaf: ??0CTCShotDefinitionDragonFireball@NThingShot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x004D5575, 24 bytes.
// Name: FableWin.pdb (the name list of one PDB).
// Calls: NThingShot::CTCShotDefinitionBase::CTCShotDefinitionBase 0x007BF460.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionDragonFireball.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionDragonFireball::CTCShotDefinitionDragonFireball(CThing& thing)
    : CTCShotDefinitionBase(thing)
{
}
