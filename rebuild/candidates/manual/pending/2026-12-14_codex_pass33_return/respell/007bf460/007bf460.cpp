// Leaf: ??0CTCShotDefinitionBase@NThingShot@@QAE@AAVCThing@@@Z
// Flags: /O2 /Oy /W3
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
// Inline-budget: the standalone HitThingsList destructor belongs to the size-optimized factory unit.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"

namespace NThingShot {
CTCShotDefinitionBase::CTCShotDefinitionBase(CThing& parent)
    : CTCBase(parent), SubShotsTriggered(false), MadeSound(false),
      CanBeDeflected(true), InitialVelocity(-1.0f), PBestCollisionThing(0),
      BestCollisionType(COLLIDE_TYPE_NONE), PBestCollisionHitLocation(0),
      MultiArrowShotType(false)
{
}
}
