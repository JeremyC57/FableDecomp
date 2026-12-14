// Leaf: ?IsEventOfThisType@CInputTypeMouseWheelMovementDownEvent@@UBE_NABVCInputEvent@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINPUTTYPEMOUSEWHEELMOVEMENTDOWNEVENT_VIRTUAL_MODEL
#include "engine/CInputTypeMouseWheelMovementDownEvent.h"
#define FABLE_RETAIL_INPUT_WHEEL_PASS33
#include "engine/CInputEvent.h"
extern const float DELTA_NOTIONAL_ZERO;
bool CInputTypeMouseWheelMovementDownEvent::IsEventOfThisType(const CInputEvent& event) const {
    const EInputEventType wheel = static_cast<EInputEventType>(14);
    if (event.GetType() == wheel) {
        float movement=event.GetMouseWheelMovement();
        if (movement < -DELTA_NOTIONAL_ZERO) return true;
    }
    return false;
}
