// CJoystickDX::SetExclusiveMode(bool exclusive) -- drop the current device (+0xd38: unacquire, release, clear), flag exclusive mode (+0xd08) and enumerate attached game controllers through the DX manager's DirectInput (+0xd40 -> +0x80, EnumDevices slot 4 with the callback 0x00AB6B10 and `this`); true when a device was created
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB6DE0, length 96 bytes.
// Callees: COM slots 8 / 2 of the device, slot 4 of IDirectInput8 (4 = DI8DEVCLASS_GAMECTRL, 1 = DIEDFL_ATTACHEDONLY). Vtable 0x0129EA7C slot 12. The argument is not read (the flag is always set).
// Shape: the flag byte stored between the pushes, `test eax,eax ; setne al`, `ret 4`.
// Name fix + port (MC2, 2026-12-18): the callback was the placeholder EnumJoysticksCallback_00ab6b10 over a local CJoystickDX model; it is
//   the PDB CJoystickDX::EnumAndInit (row 0x00AB6B10), and the row now uses engine/CJoystickDX.h (opt-in FABLE_RETAIL_CJOYSTICKDX_ENUMANDINIT,
//   which declares this override and the callback). InputManagerDX is engine/CInputManagerDX.h, DInput (+0x80) read through
//   its inline GetDInput(); EnumDevices is declared by engine/DirectInputDevice8.h. Same bytes.
// Leaf: ?SetExclusiveMode@CJoystickDX@@UAE_N_N@Z
#include "fable_compiler.h"
#define FABLE_RETAIL_CJOYSTICKDX
#define FABLE_RETAIL_CJOYSTICKDX_UPDATEEVENTS
#define FABLE_RETAIL_CJOYSTICKDX_ENUMANDINIT
#define FABLE_RETAIL_DIRECTINPUTDEVICE8_WITHOUT_DEVICE
#define FABLE_RETAIL_DIRECTINPUT8_ENUMDEVICES
#include "engine/CJoystickDX.h"
#include "engine/DirectInputDevice8.h"
#include "engine/CInputManagerDX.h"
#define DI8DEVCLASS_GAMECTRL 4
#define DIEDFL_ATTACHEDONLY  0x00000001

bool CJoystickDX::SetExclusiveMode(bool exclusive)
{
    if (DJoystick) {
        DJoystick->Unacquire();
        DJoystick->Release();
        DJoystick = 0;
    }
    ExclusiveMode = true;
    InputManagerDX->GetDInput()->EnumDevices(DI8DEVCLASS_GAMECTRL, EnumAndInit, this, DIEDFL_ATTACHEDONLY);
    return DJoystick != 0 ? true : false;
}
