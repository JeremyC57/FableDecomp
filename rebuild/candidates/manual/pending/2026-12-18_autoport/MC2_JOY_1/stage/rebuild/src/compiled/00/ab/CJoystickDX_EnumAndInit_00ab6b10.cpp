// CJoystickDX::EnumAndInit(const DIDEVICEINSTANCEW*, void*) -- the DirectInput joystick enumeration callback: create the device, set the joystick data format, exclusive foreground cooperation with the game window, X/Y range 0..0x10000, X/Y dead zone 2000 and a 64-entry buffer, acquire it and keep it (stop the enumeration); any failure releases the device and continues
// Leaf: ?EnumAndInit@CJoystickDX@@KGHPBUDIDEVICEINSTANCEW@@PAX@Z
// Name: Ego_r.pdb (0x00C57100) + FableWin.pdb (0x034BA430); declared by the new header opt-in FABLE_RETAIL_CJOYSTICKDX_ENUMANDINIT.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AB6B10, 506 bytes (512 with padding), __stdcall, `ret 8`; returns DIENUM_CONTINUE (1) / DIENUM_STOP (0).
// Callees: IDirectInput8W::CreateDevice (slot 3) on CInputManagerDX::DInput (+0x80; Ego_r.pdb +0x90), IDirectInputDevice8W SetDataFormat (11),
//   SetCooperativeLevel (13), SetProperty (6), Acquire (7), Release (2); GFGetSystemManager 0x009A4EC0 (ApplicationWinHandle +0x94).
// Data: c_dfDIJoystick 0x012AE20C (dinput8.lib: dwSize 0x18, dwObjSize 0x10, DIDF_ABSAXIS, dwDataSize 0x50, 44 objects).
// Layout: CJoystickDX DJoystick +0xd38, Acquired +0xd3c, InputManagerDX +0xd40 (engine/CJoystickDX.h).
// Shape: each property struct is filled field by field before its SetProperty (the range and dead-zone structs reused for Y), and the
//   buffer-size result is accepted when DI_OK or DI_POLLEDDEVICE. CInputManagerDX has no shared header: modelled here up to DInput. Levers: none.
#include "fable_compiler.h"
#define FABLE_RETAIL_CJOYSTICKDX
#define FABLE_RETAIL_CJOYSTICKDX_UPDATEEVENTS
#define FABLE_RETAIL_CJOYSTICKDX_ENUMANDINIT
#define FABLE_RETAIL_CSYSTEMMANAGER_MOUSE
#include "engine/CJoystickDX.h"

// DirectInput 8 (dinput.h): the parts this callback uses.
struct _GUID;
struct IUnknown;
struct DIDEVICEINSTANCEW {
    unsigned long dwSize;                                  // +0x00
    unsigned char guidInstance[16];                        // +0x04 GUID
};
struct DIDATAFORMAT;
extern "C" const DIDATAFORMAT c_dfDIJoystick;              // 0x012AE20C (dinput8.lib)
struct DIPROPHEADER { unsigned long dwSize, dwHeaderSize, dwObj, dwHow; };
struct DIPROPDWORD { DIPROPHEADER diph; unsigned long dwData; };
struct DIPROPRANGE { DIPROPHEADER diph; long lMin, lMax; };
#define DIPH_DEVICE   0
#define DIPH_BYOFFSET 1
#define DIPROP_BUFFERSIZE (*(const _GUID*)1)
#define DIPROP_RANGE      (*(const _GUID*)4)
#define DIPROP_DEADZONE   (*(const _GUID*)5)
#define DISCL_EXCLUSIVE  0x00000001
#define DISCL_FOREGROUND 0x00000004
#define DI_OK            0
#define DI_POLLEDDEVICE  2
struct IDirectInput8W {
    virtual long __stdcall QueryInterface(const _GUID& riid, void** object);                       // slot 0
    virtual unsigned long __stdcall AddRef();                                                     // slot 1
    virtual unsigned long __stdcall Release();                                                    // slot 2
    virtual long __stdcall CreateDevice(const _GUID& guid, IDirectInputDevice8W** device, IUnknown* outer);   // slot 3 (+0x0c)
};
class CInputManagerDX { public:
    unsigned char   _pad00[0x80];
    IDirectInput8W* DInput;                                // +0x80 (Ego_r.pdb +0x90)
};

int __stdcall CJoystickDX::EnumAndInit(const DIDEVICEINSTANCEW* instance, void* context)
{
    CJoystickDX* joystick = (CJoystickDX*)context;
    IDirectInputDevice8W* device;
    if (joystick->InputManagerDX->DInput->CreateDevice(*(const _GUID*)instance->guidInstance, &device, 0) != 0)
        return 1;
    if (device->SetDataFormat(&c_dfDIJoystick) != 0) {
        device->Release();
        return 1;
    }
    if (device->SetCooperativeLevel(GFGetSystemManager()->GetApplicationWinHandle(), DISCL_EXCLUSIVE | DISCL_FOREGROUND) != 0) {
        device->Release();
        return 1;
    }
    DIPROPRANGE range;
    range.diph.dwSize = sizeof(DIPROPRANGE);
    range.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    range.diph.dwObj = 0;
    range.diph.dwHow = DIPH_BYOFFSET;
    range.lMin = 0;
    range.lMax = 0x10000;
    if (device->SetProperty(DIPROP_RANGE, &range.diph) != 0) {
        device->Release();
        return 1;
    }
    range.diph.dwSize = sizeof(DIPROPRANGE);
    range.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    range.diph.dwObj = 4;
    range.diph.dwHow = DIPH_BYOFFSET;
    range.lMin = 0;
    range.lMax = 0x10000;
    if (device->SetProperty(DIPROP_RANGE, &range.diph) != 0) {
        device->Release();
        return 1;
    }
    DIPROPDWORD deadZone;
    deadZone.diph.dwSize = sizeof(DIPROPDWORD);
    deadZone.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    deadZone.diph.dwObj = 0;
    deadZone.diph.dwHow = DIPH_BYOFFSET;
    deadZone.dwData = 2000;
    if (device->SetProperty(DIPROP_DEADZONE, &deadZone.diph) != 0) {
        device->Release();
        return 1;
    }
    deadZone.diph.dwSize = sizeof(DIPROPDWORD);
    deadZone.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    deadZone.diph.dwObj = 4;
    deadZone.diph.dwHow = DIPH_BYOFFSET;
    deadZone.dwData = 2000;
    if (device->SetProperty(DIPROP_DEADZONE, &deadZone.diph) != 0) {
        device->Release();
        return 1;
    }
    DIPROPDWORD buffer;
    buffer.diph.dwSize = sizeof(DIPROPDWORD);
    buffer.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    buffer.diph.dwObj = 0;
    buffer.diph.dwHow = DIPH_DEVICE;
    buffer.dwData = 64;
    long result = device->SetProperty(DIPROP_BUFFERSIZE, &buffer.diph);
    if (result != DI_OK && result != DI_POLLEDDEVICE) {
        device->Release();
        return 1;
    }
    if (device->Acquire() != 0) {
        device->Release();
        joystick->Acquired = false;
        return 1;
    }
    joystick->Acquired = true;
    joystick->DJoystick = device;
    return 0;
}
