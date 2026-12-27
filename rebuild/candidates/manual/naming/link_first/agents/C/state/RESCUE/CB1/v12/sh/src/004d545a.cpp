// NThingShot::CTCShotDefinitionThrow::CTCShotDefinitionThrow(CThing& thing) -- the base's constructor, then the class's own table
// Leaf: ??0CTCShotDefinitionThrow@NThingShot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x004D545A, 24 bytes.
// Name: FableWin.pdb (the name list of one PDB).
// Calls: NThingShot::CTCShotDefinitionBase::CTCShotDefinitionBase 0x007BF460.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionThrowPredictive.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionThrow::CTCShotDefinitionThrow(CThing& thing)
    : CTCShotDefinitionBase(thing)
{
}
