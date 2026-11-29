// Leaf: ?OnInitialActivate@CTCWeatherVane@@UAEXXZ
// Flags: (none)
// Ego_d tc_weathervane.cpp lines 11-13. The editor sets the angle, then adds half a turn.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCWEATHERVANE_PASS30
#include "engine/CTCWeatherVane.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"

void CTCWeatherVane::OnInitialActivate()
{
    CTCPhysicsBase* physics = ParentThing.GetPhysicsTC();
    InitialOffsetXY = physics ? physics->GetFacingAngleXY() : 0.0f;
    InitialOffsetXY += 0.5f;
}
