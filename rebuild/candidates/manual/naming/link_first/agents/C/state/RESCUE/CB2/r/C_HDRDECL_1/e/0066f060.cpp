// private: EInputEventType __thiscall CInputTypeMouseButtonEvent::GetEventTypeFromGeneralButtonType(EInputButtonEventType) const
// Leaf: ?GetEventTypeFromGeneralButtonType@CInputTypeMouseButtonEvent@@ABE?AW4EInputEventType@@W4EInputButtonEventType@@@Z
// CInputTypeMouseButtonEvent::GetEventTypeFromGeneralButtonType(EInputButtonEventType type) const -- map (button, pressed/held/released) to the mouse input event type
// Retail: Fable.exe @ 0x0066F060, 280 bytes.
// 0x0066F1A8, 0x0066F1D8). Called by IsEventOfThisTypeInQueue (0x0066F6D0, landed). The general type (1..3) picks one
// inner switch on Button (+0x04, EMouseButtonControl 1..12; 4..7 and anything else give 0): the left / middle / right
// buttons map to 4/7/10 (type 1), 5/8/11 (type 2), 6/9/12 (type 3); buttons 8..12 to 22..26, 27..31, 32..36.
// Case order left, middle, right lays the return blocks out as retail (VC emits them in source order).
// Layout: engine/CInputTypeMouseButtonEvent.h (Button +0x04).
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#define FABLE_RETAIL_ACTION_NAME_PASS33
#define FABLE_RETAIL_COMBAT_INPUT_PASS26
#define FABLE_RETAIL_PROCESS_ROLLING_PASS30
#define FABLE_RETAIL_CINPUTTYPEMOUSEBUTTONEVENT_GETEVENTTYPE
#include "engine/C2DVector.h"
#include "engine/CInputEvent.h"
#include "engine/EInputButtonEventType.h"
#include "engine/CInputTypeMouseButtonEvent.h"

EInputEventType CInputTypeMouseButtonEvent::GetEventTypeFromGeneralButtonType(EInputButtonEventType type) const
{
    switch (type) {
    case INPUT_BUTTON_TYPE_PRESSED:
        switch (Button) {
        case MOUSE_BUTTON_LEFT_CONTROL: return EInputEventType(4);
        case MOUSE_BUTTON_MIDDLE_CONTROL: return EInputEventType(7);
        case MOUSE_BUTTON_RIGHT_CONTROL: return EInputEventType(10);
        case MOUSE_BUTTON_4_CONTROL: return EInputEventType(22);
        case MOUSE_BUTTON_5_CONTROL: return EInputEventType(23);
        case MOUSE_BUTTON_6_CONTROL: return EInputEventType(24);
        case MOUSE_BUTTON_7_CONTROL: return EInputEventType(25);
        case MOUSE_BUTTON_8_CONTROL: return EInputEventType(26);
        }
        break;
    case INPUT_BUTTON_TYPE_HELD:
        switch (Button) {
        case MOUSE_BUTTON_LEFT_CONTROL: return EInputEventType(5);
        case MOUSE_BUTTON_MIDDLE_CONTROL: return EInputEventType(8);
        case MOUSE_BUTTON_RIGHT_CONTROL: return EInputEventType(11);
        case MOUSE_BUTTON_4_CONTROL: return EInputEventType(27);
        case MOUSE_BUTTON_5_CONTROL: return EInputEventType(28);
        case MOUSE_BUTTON_6_CONTROL: return EInputEventType(29);
        case MOUSE_BUTTON_7_CONTROL: return EInputEventType(30);
        case MOUSE_BUTTON_8_CONTROL: return EInputEventType(31);
        }
        break;
    case INPUT_BUTTON_TYPE_RELEASED:
        switch (Button) {
        case MOUSE_BUTTON_LEFT_CONTROL: return EInputEventType(6);
        case MOUSE_BUTTON_MIDDLE_CONTROL: return EInputEventType(9);
        case MOUSE_BUTTON_RIGHT_CONTROL: return EInputEventType(12);
        case MOUSE_BUTTON_4_CONTROL: return EInputEventType(32);
        case MOUSE_BUTTON_5_CONTROL: return EInputEventType(33);
        case MOUSE_BUTTON_6_CONTROL: return EInputEventType(34);
        case MOUSE_BUTTON_7_CONTROL: return EInputEventType(35);
        case MOUSE_BUTTON_8_CONTROL: return EInputEventType(36);
        }
        break;
    }
    return EInputEventType(0);
}
