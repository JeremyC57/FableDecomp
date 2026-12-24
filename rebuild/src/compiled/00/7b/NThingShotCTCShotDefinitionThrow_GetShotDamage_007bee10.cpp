// NThingShot::CTCShotDefinitionBase::GetShotDamage() const -- the shot def's HitThingDamage times the damage multiplier
// Leaf: ?GetShotDamage@CTCShotDefinitionBase@NThingShot@@UBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007BEE10, 10 bytes, thiscall; slot 31 of 13 class tables of the shot definitions.
// Name: Ego_r.pdb and FableWin.pdb. Was named after CTCShotDefinitionThrow, whose table 0x0123CDC4 holds the inherited function.
// Caller: 0x007BDCFC, CTCShotDefinitionMultiArrow::GetShotDamage, the override that calls its base (at 0x007BDD6B).
// Shape: `mov eax,[ecx+38h] ; fld [eax+54h] ; fmul [ecx+44h]`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#include "engine/ETCInterfaceType.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"

float NThingShot::CTCShotDefinitionBase::GetShotDamage() const
{
    return DamageMultiplier * PShotDef->HitThingDamage;
}
