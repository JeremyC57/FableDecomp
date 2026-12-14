// Flags: /O2 /Oy /W3
// Leaf: ?GetJoystickPosition@CInputEvent@@QBE?AVC2DVector@@XZ
// Ego_r 00B6ED80 and FableWin 0317B2A0 place the transform in lib_input_event.obj.
#include <stddef.h>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CInputEvent.h"

namespace {
C2DVector FABLE_FASTCALL TransformControllerInputFromRadiallyToRectangularlyLimited(const C2DVector&);
}

C2DVector CInputEvent::GetJoystickPosition() const
{
    C2DVector position = TransformControllerInputFromRadiallyToRectangularlyLimited(Data.JoystickPos);
    return position;
}
