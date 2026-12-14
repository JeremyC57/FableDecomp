// Leaf: ?GetJoystickButtonPressureFraction@CInputEvent@@QBEMXZ
// Flags: /O2 /Oy /W3
#include <stddef.h>
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_INPUT_WHEEL_PASS33
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
float CInputEvent::GetJoystickButtonPressureFraction() const { return Data.JoystickButtonPressure; }
