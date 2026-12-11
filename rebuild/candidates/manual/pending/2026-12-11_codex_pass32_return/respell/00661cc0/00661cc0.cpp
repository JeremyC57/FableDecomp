// Leaf: ?GetPersonalSpaceRadius@CThingCreatureBase@@SIMXZ
// Flags: /Gr
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_PERSONALSPACE_PASS24
#include "engine/CThingCreatureBase.h"

// FableWin S_LDATA32, section 3 + 831172. The original TU defines the
// read-only personal-space radius beside the creature's other defaults.
static const float PERSONAL_SPACE_RADIUS = 0.8f;
float CThingCreatureBase::GetPersonalSpaceRadius() { return PERSONAL_SPACE_RADIUS; }
