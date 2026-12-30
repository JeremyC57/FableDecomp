// CInputTypeMouseButtonEvent::GetEventTypeFromGeneralButtonType(EInputButtonEventType type) const -- the input event of the mouse button for "pressed", "held" or "released"
// Leaf: ?GetEventTypeFromGeneralButtonType@CInputTypeMouseButtonEvent@@ABE?AW4EInputEventType@@W4EInputButtonEventType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066F060, 424 bytes with its switch tables. Called by IsEventOfThisTypeInQueue 0x0066F6D0 and at 0x0066F1A8 / 0x0066F1D8.
// Shape: one switch on Button for each type; the return blocks stand in the order left, middle, right, as Fable.exe has them.
#define FABLE_RETAIL_COMBAT_INPUT_PASS26
#define FABLE_RETAIL_PROCESS_ROLLING_PASS30
#define FABLE_RETAIL_ACTION_NAME_PASS33
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#define FABLE_RETAIL_CINPUTEVENT_ALL_EVENTTYPES
#define FABLE_RETAIL_CINPUTTYPEMOUSEBUTTONEVENT_GETEVENTTYPE
#include "engine/EInputButtonEventType.h"
#include "engine/CInputEvent.h"
#include "engine/CInputTypeMouseButtonEvent.h"
EInputEventType CInputTypeMouseButtonEvent::GetEventTypeFromGeneralButtonType(EInputButtonEventType type) const
{
    switch (type) {
    case INPUT_BUTTON_TYPE_PRESSED:
        switch (Button) {
        case MOUSE_BUTTON_LEFT_CONTROL: return IE_LMB_PRESSED;
        case MOUSE_BUTTON_MIDDLE_CONTROL: return IE_MMB_PRESSED;
        case MOUSE_BUTTON_RIGHT_CONTROL: return IE_RMB_PRESSED;
        case MOUSE_BUTTON_4_CONTROL: return IE_MB4_PRESSED;
        case MOUSE_BUTTON_5_CONTROL: return IE_MB5_PRESSED;
        case MOUSE_BUTTON_6_CONTROL: return IE_MB6_PRESSED;
        case MOUSE_BUTTON_7_CONTROL: return IE_MB7_PRESSED;
        case MOUSE_BUTTON_8_CONTROL: return IE_MB8_PRESSED;
        }
        break;
    case INPUT_BUTTON_TYPE_HELD:
        switch (Button) {
        case MOUSE_BUTTON_LEFT_CONTROL: return IE_LMB_HELD;
        case MOUSE_BUTTON_MIDDLE_CONTROL: return IE_MMB_HELD;
        case MOUSE_BUTTON_RIGHT_CONTROL: return IE_RMB_HELD;
        case MOUSE_BUTTON_4_CONTROL: return IE_MB4_HELD;
        case MOUSE_BUTTON_5_CONTROL: return IE_MB5_HELD;
        case MOUSE_BUTTON_6_CONTROL: return IE_MB6_HELD;
        case MOUSE_BUTTON_7_CONTROL: return IE_MB7_HELD;
        case MOUSE_BUTTON_8_CONTROL: return IE_MB8_HELD;
        }
        break;
    case INPUT_BUTTON_TYPE_RELEASED:
        switch (Button) {
        case MOUSE_BUTTON_LEFT_CONTROL: return IE_LMB_RELEASED;
        case MOUSE_BUTTON_MIDDLE_CONTROL: return IE_MMB_RELEASED;
        case MOUSE_BUTTON_RIGHT_CONTROL: return IE_RMB_RELEASED;
        case MOUSE_BUTTON_4_CONTROL: return IE_MB4_RELEASED;
        case MOUSE_BUTTON_5_CONTROL: return IE_MB5_RELEASED;
        case MOUSE_BUTTON_6_CONTROL: return IE_MB6_RELEASED;
        case MOUSE_BUTTON_7_CONTROL: return IE_MB7_RELEASED;
        case MOUSE_BUTTON_8_CONTROL: return IE_MB8_RELEASED;
        }
        break;
    }
    return IE_NULL;
}
