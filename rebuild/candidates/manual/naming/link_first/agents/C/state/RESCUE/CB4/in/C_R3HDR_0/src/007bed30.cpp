// 007bed30 NThingShot::CTCShotDefinitionBase::SetKnockDown
// Flags: /Gr
// Leaf: ?SetKnockDown@CTCShotDefinitionBase@NThingShot@@QAEX_N@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SETKNOCKDOWN
#include "rebuild_abi.h"
#include "engine/ETCInterfaceType.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"

void NThingShot::CTCShotDefinitionBase::SetKnockDown(bool value)
{
    KnockDown = value;
}
