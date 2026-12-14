// Leaf: ?GetType@CInputTypeMouseButtonEvent@@UBE?AW4EInputType@NControlSystem@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeMouseButtonEvent.h"
NControlSystem::EInputType CInputTypeMouseButtonEvent::GetType()const{
    return NControlSystem::INPUT_TYPE_MOUSE_BUTTON;
}
