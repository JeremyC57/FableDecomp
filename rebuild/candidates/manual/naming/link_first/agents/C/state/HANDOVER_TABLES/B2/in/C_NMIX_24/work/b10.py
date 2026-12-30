from pre import SD,AI
from b3 import *
t=rd('00917a10')
wr('00917a10','''// CAIStateGroup_Clean::IsRunnable() -- runnable when there is a building whose sim definition may be cleaned (property bit 5 clear), which has physics, and whose bounding centre lies inside it
// Leaf: ?IsRunnable@CAIStateGroup_Clean@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00917A10, 184 bytes (+ int3 padding), slot 11 of the class table 0x01289A4C.
// Callees: the own virtual slot 14 (GetBuilding), CThingBuilding::PeekPSimDefinition 0x0082D2D0 (returns the CDefPointer by value), CTCPhysicsBase::GetBoundingInfo 0x006AF640, CThingBuilding::IsPointInside 0x0082D000.
// Classes: the shared headers. The answer of IsPointInside is held in bl while the definition is released.
'''+SD+AI.replace('#define FABLE_RETAIL_CTHINGAICREATURE\n','#define FABLE_RETAIL_CTHINGAICREATURE\n#define FABLE_RETAIL_CTCPHYSICSBASE\n')+'''#include "fable_compiler.h"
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
}''')
