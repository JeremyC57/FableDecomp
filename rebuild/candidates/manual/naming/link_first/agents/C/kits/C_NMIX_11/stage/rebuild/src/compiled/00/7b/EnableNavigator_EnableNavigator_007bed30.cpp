// NThingShot::CTCShotDefinitionBase::SetKnockDown(bool knock_down) -- says whether the shot knocks down what it hits
// Leaf: ?SetKnockDown@CTCShotDefinitionBase@NThingShot@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007BED30, 10 bytes, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. KnockDown is at +0x66; IsKnockDown 0x007BED70 reads the same byte.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SETKNOCKDOWN
#include "engine/NThingShot_CTCShotDefinitionBase.h"

void NThingShot::CTCShotDefinitionBase::SetKnockDown(bool knock_down)
{
    KnockDown = knock_down;
}
