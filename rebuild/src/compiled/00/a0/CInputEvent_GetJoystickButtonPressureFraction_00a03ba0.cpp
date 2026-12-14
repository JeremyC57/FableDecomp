//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00446ef0/respell/00a03ba0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
