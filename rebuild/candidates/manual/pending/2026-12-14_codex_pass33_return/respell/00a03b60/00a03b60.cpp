// Leaf: ?GetDeviceNumber@CInputEvent@@QBEJXZ
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#include "engine/CInputEvent.h"

long CInputEvent::GetDeviceNumber() const
{
    return DeviceNumber;
}
