// CJoystick::ProcessMaintainedEvents(const CInputEvent*). Leaf: ProcessMaintainedEvents
// Leaf: ?ProcessMaintainedEvents@CJoystick@@IAEXPBVCInputEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E4470.
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#define FABLE_RETAIL_CJOYSTICK_MAINTAINEDEVENTS_LIST
#define FABLE_RETAIL_INPUT_WHEEL_PASS33
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENT_ALL_EVENTTYPES
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_CINPUTEVENT_JOYSTICK_SETTERS
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CJoystick.h"

void CJoystick::ProcessMaintainedEvents(const CInputEvent* event)
{
    if (event->GetType() == IE_JOYSTICK_BUTTON_PRESSED) {
        MaintainedEventsList.push_back();
        CMaintainedEvent& held = MaintainedEventsList.back();
        C2DVector position;
        position = event->GetJoystickPosition();
        held.Event.SetAsJoystickButtonHeld(event->GetJoystickButton(), event->GetJoystickButtonPressureFraction(), position, event->StartTime);
        held.Event.DeviceNumber = event->DeviceNumber;
    } else if (event->GetType() == IE_JOYSTICK_BUTTON_RELEASED) {
        for (std::list<CMaintainedEvent>::iterator it = MaintainedEventsList.begin(); it != MaintainedEventsList.end(); ++it) {
            if (it->Event.GetType() == IE_JOYSTICK_BUTTON_HELD && it->Event.GetJoystickButton() == event->GetJoystickButton()) {
                MaintainedEventsList.erase(it);
                break;
            }
        }
    }
}
