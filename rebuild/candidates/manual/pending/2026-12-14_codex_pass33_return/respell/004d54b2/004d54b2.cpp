// Leaf: ??0CTCShotDefinitionThrowPredictive@NThingShot@@QAE@AAVCThing@@@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23
#define FABLE_RETAIL_NTHINGSHOT_CTCSHOTDEFINITIONBASE_VSLOTS3
#define FABLE_RETAIL_SHOT_BASE_CTOR_PASS33
#define FABLE_RETAIL_THROW_CTOR_PASS33
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/NThingShot_CTCShotDefinitionThrowPredictive.h"

namespace NThingShot {
CTCShotDefinitionThrowPredictive::CTCShotDefinitionThrowPredictive(CThing& thing)
    : CTCShotDefinitionThrow(thing)
{
}
}
