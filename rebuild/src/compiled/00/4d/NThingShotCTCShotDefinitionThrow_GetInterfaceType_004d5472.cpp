// NThingShot::CTCShotDefinitionBase::GetInterfaceType() const -- the component's interface type, 119
// Leaf: ?GetInterfaceType@CTCShotDefinitionBase@NThingShot@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D5472, 4 bytes, thiscall; slot 21 of 14 class tables of the shot definitions.
// Name: Ego_r.pdb and FableWin.pdb. Was named after CTCShotDefinitionThrow, whose table 0x0123CDC4 holds the inherited function.
#pragma optimize("s", on)   // a size-optimised unit (`push`/`pop` for the constant)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_SHOT_BASE_CTOR_PASS33
#include "engine/ETCInterfaceType.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"

ETCInterfaceType NThingShot::CTCShotDefinitionBase::GetInterfaceType() const
{
    return TCI_SHOT_DEFINITION;
}
