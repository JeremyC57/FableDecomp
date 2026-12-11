// Leaf: ?GetJoystickPosition@CInputEvent@@QBE?AVC2DVector@@XZ
// Use the original lib_input_event.obj definition of the anonymous helper in this translation unit.
#include "../../rows/00a04200/00a04200.cpp"
#include <stddef.h>
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#include "engine/CInputEvent.h"
C2DVector CInputEvent::GetJoystickPosition() const
{
    C2DVector position=TransformControllerInputFromRadiallyToRectangularlyLimited(Data.JoystickPos);
    return position;
}
