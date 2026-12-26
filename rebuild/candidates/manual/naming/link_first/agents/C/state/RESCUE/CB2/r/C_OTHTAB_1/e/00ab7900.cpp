// CJoystickDX::GetJoystickDeviceNumber() const -- always device 0
// Leaf: ?GetJoystickDeviceNumber@CJoystickDX@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AB7900, slot 8 of the class table 0x0129EA7C. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CJOYSTICKDX
#include "engine/CJoystickDX.h"

long CJoystickDX::GetJoystickDeviceNumber() const
{
    return 0;
}
