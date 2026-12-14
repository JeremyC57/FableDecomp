// Leaf: ?IsInputTypeWithMouseButton@CInputTypeMouseButtonEvent@@UBE_NW4EMouseButtonControl@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeMouseButtonEvent.h"
bool CInputTypeMouseButtonEvent::IsInputTypeWithMouseButton(EMouseButtonControl button) const {return Button==button;}
