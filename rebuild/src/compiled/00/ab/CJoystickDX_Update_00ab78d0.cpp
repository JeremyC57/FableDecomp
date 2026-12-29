// CJoystickDX::Update() -- the base class's Update (empty), then the buffered DirectInput events
// Leaf: ?Update@CJoystickDX@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB78D0, 16 bytes; slot 10 of the table 0x0129EA7C.
// Callees: CJoystick::Update 0x009E41B0, CJoystickDX::UpdateEvents 0x00AB6E40 (a jump, its result is not used).
#define FABLE_RETAIL_VT_CJOYSTICKDX
#define FABLE_RETAIL_CJOYSTICKDX_UPDATEEVENTS
#include "engine/CJoystickDX.h"

void CJoystickDX::Update()
{
    CJoystick::Update();
    UpdateEvents();
}
