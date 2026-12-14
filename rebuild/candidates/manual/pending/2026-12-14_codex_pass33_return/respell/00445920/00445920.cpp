// Leaf: ?GetMouseWheelMovement@CGamePlayerInterface@@QBEMABVCInputEvent@@@Z
// Flags: /O2 /Oy /W3
// CInputProcessGameBase::GetMouseWheelMovement at 00687D40 calls this wrapper.
#include <stddef.h>
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_INPUT_WHEEL_PASS33
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
#include "engine/CGamePlayerInterface.h"

float CGamePlayerInterface::GetMouseWheelMovement(const CInputEvent& event) const
{
    return event.GetMouseWheelMovement();
}
