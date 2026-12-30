// CAIStateGroup_Clean::IsRunnable() -- runnable when there is a building whose sim definition may be cleaned (property bit 5 clear), which has physics, and whose bounding centre lies inside it
// Leaf: ?IsRunnable@CAIStateGroup_Clean@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00917A10, 184 bytes (+ int3 padding), slot 11 of the class table 0x01289A4C.
// Callees: the own virtual slot 14 (GetBuilding), CThingBuilding::PeekPSimDefinition 0x0082D2D0 (returns the CDefPointer by value), CTCPhysicsBase::GetBoundingInfo 0x006AF640, CThingBuilding::IsPointInside 0x0082D000.
// Classes: the shared headers. The answer of IsPointInside is held in bl while the definition is released.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_PEEKSIMDEF
#define FABLE_RETAIL_CSIMBUILDINGDEF
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CAIStateGroup_Clean.h"

bool CAIStateGroup_Clean::IsRunnable()
{
    if (!GetBuilding())
        return false;
    CDefPointer<const CSimBuildingDef> def = GetBuilding()->PeekPSimDefinition();
    if (def.Get() && (def->Property & 0x20))
        return false;
    if (!GetBuilding()->GetPhysicsTC())
        return false;
    float radius;
    C3DVector pos;
    GetBuilding()->GetPhysicsTC()->GetBoundingInfo(pos, radius);
    return GetBuilding()->IsPointInside(pos);
}
