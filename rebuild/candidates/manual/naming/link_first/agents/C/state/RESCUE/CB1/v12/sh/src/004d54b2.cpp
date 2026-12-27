// NThingShot::CTCShotDefinitionThrowPredictive::CTCShotDefinitionThrowPredictive(CThing& thing) -- the base's constructor, then the class's own table
// Leaf: ??0CTCShotDefinitionThrowPredictive@NThingShot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x004D54B2, 24 bytes.
// Name: FableWin.pdb (the name list of one PDB).
// Calls: NThingShot::CTCShotDefinitionThrow::CTCShotDefinitionThrow 0x004D545A.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionThrowPredictive.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionThrowPredictive::CTCShotDefinitionThrowPredictive(CThing& thing)
    : CTCShotDefinitionThrow(thing)
{
}
