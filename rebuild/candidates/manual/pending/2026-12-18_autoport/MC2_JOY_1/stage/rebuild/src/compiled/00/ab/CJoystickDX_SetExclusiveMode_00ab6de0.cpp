// CJoystickDX::SetExclusiveMode(bool exclusive) -- drop the current device (+0xd38: unacquire, release, clear), flag exclusive mode (+0xd08) and enumerate attached game controllers through the DX manager's DirectInput (+0xd40 -> +0x80, EnumDevices slot 4 with the callback 0x00AB6B10 and `this`); true when a device was created
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB6DE0, length 96 bytes.
// Callees: COM slots 8 / 2 of the device, slot 4 of IDirectInput8 (4 = DI8DEVCLASS_GAMECTRL, 1 = DIEDFL_ATTACHEDONLY). Vtable 0x0129EA7C slot 12. The argument is not read (the flag is always set).
// Shape: the flag byte stored between the pushes, `test eax,eax ; setne al`, `ret 4`.
// Name fix + port (MC2, 2026-12-18): the callback was the placeholder EnumJoysticksCallback_00ab6b10 over a local CJoystickDX model; it is
//   the PDB CJoystickDX::EnumAndInit (row 0x00AB6B10), and the row now uses engine/CJoystickDX.h (opt-in FABLE_RETAIL_CJOYSTICKDX_ENUMANDINIT,
//   which declares this override and the callback). CInputManagerDX has no shared header: modelled here up to DInput (+0x80). Same bytes.
// Leaf: ?SetExclusiveMode@CJoystickDX@@UAE_N_N@Z
#include "fable_compiler.h"
#define FABLE_RETAIL_CJOYSTICKDX
#define FABLE_RETAIL_CJOYSTICKDX_UPDATEEVENTS
#define FABLE_RETAIL_CJOYSTICKDX_ENUMANDINIT
#include "engine/CJoystickDX.h"
struct _GUID;
struct IUnknown;
#define DI8DEVCLASS_GAMECTRL 4
#define DIEDFL_ATTACHEDONLY  0x00000001
struct IDirectInput8W {
    virtual long __stdcall QueryInterface(const _GUID& riid, void** object);                       // slot 0
    virtual unsigned long __stdcall AddRef();                                                     // slot 1
    virtual unsigned long __stdcall Release();                                                    // slot 2
    virtual long __stdcall CreateDevice(const _GUID& guid, IDirectInputDevice8W** device, IUnknown* outer);   // slot 3
    virtual long __stdcall EnumDevices(unsigned long devClass, void* callback, void* ref, unsigned long flags);   // slot 4 (+0x10)
};
class CInputManagerDX { public:
    unsigned char   _pad00[0x80];
    IDirectInput8W* DInput;                                // +0x80 (Ego_r.pdb +0x90)
};

bool CJoystickDX::SetExclusiveMode(bool exclusive)
{
    if (DJoystick) {
        DJoystick->Unacquire();
        DJoystick->Release();
        DJoystick = 0;
    }
    ExclusiveMode = true;
    InputManagerDX->DInput->EnumDevices(DI8DEVCLASS_GAMECTRL, (void*)EnumAndInit, this, DIEDFL_ATTACHEDONLY);
    return DJoystick != 0 ? true : false;
}
