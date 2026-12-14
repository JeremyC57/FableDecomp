// Leaf: ??0CInputTypeMouseButtonEvent@@QAE@W4EMouseButtonControl@@ABVC2DVector@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeMouseButtonEvent.h"

CInputTypeMouseButtonEvent::CInputTypeMouseButtonEvent(EMouseButtonControl button,const C2DVector& direction) : Button(button),ControlDirection(direction) {}
