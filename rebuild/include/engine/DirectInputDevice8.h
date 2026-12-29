#ifndef FABLE_ENGINE_DIRECTINPUTDEVICE8_H
#define FABLE_ENGINE_DIRECTINPUTDEVICE8_H
// Microsoft DirectX 8 dinput.h (DIRECTINPUT_VERSION 0x0800, Unicode): the COM interfaces and records that the engine's DirectInput devices use, in the order of dinput.h.
struct _GUID;
struct DIDEVCAPS;
struct DIDATAFORMAT;
struct DIDEVICEOBJECTINSTANCEW;
#ifdef FABLE_RETAIL_DIRECTINPUT8_ENUMDEVICES
struct DIDEVICEINSTANCEW;
#endif
struct DIPROPHEADER { unsigned long dwSize, dwHeaderSize, dwObj, dwHow; };
struct DIPROPDWORD { DIPROPHEADER diph; unsigned long dwData; };
struct DIDEVICEOBJECTDATA;
#ifndef FABLE_RETAIL_DIRECTINPUTDEVICE8_WITHOUT_DEVICE   // set by a row that reads engine/CJoystickDX.h, which has this interface itself
struct IDirectInputDevice8W {
    virtual long __stdcall QueryInterface(const _GUID& riid, void** object) = 0;                       // slot 0
    virtual unsigned long __stdcall AddRef() = 0;                                                      // slot 1
    virtual unsigned long __stdcall Release() = 0;                                                     // slot 2 (+0x08)
    virtual long __stdcall GetCapabilities(DIDEVCAPS* caps) = 0;                                       // slot 3
    virtual long __stdcall EnumObjects(int (__stdcall* callback)(const DIDEVICEOBJECTINSTANCEW*, void*), void* ref, unsigned long flags) = 0;   // slot 4
    virtual long __stdcall GetProperty(const _GUID& property, DIPROPHEADER* header) = 0;               // slot 5
    virtual long __stdcall SetProperty(const _GUID& property, const DIPROPHEADER* header) = 0;         // slot 6 (+0x18)
    virtual long __stdcall Acquire() = 0;                                                              // slot 7 (+0x1c)
    virtual long __stdcall Unacquire() = 0;                                                            // slot 8 (+0x20)
    virtual long __stdcall GetDeviceState(unsigned long size, void* data) = 0;                         // slot 9
    virtual long __stdcall GetDeviceData(unsigned long size, DIDEVICEOBJECTDATA* data, unsigned long* count, unsigned long flags) = 0;   // slot 10
    virtual long __stdcall SetDataFormat(const DIDATAFORMAT* format) = 0;                              // slot 11 (+0x2c)
};
#else
struct IDirectInputDevice8W;
#endif
struct IDirectInput8W {
    virtual long __stdcall QueryInterface(const _GUID& riid, void** object) = 0;                       // slot 0
    virtual unsigned long __stdcall AddRef() = 0;                                                      // slot 1
    virtual unsigned long __stdcall Release() = 0;                                                     // slot 2
    virtual long __stdcall CreateDevice(const _GUID& guid, IDirectInputDevice8W** device, void* outer) = 0;   // slot 3 (+0x0c)
#ifdef FABLE_RETAIL_DIRECTINPUT8_ENUMDEVICES
    // Opt-in (row 0x00AB6DE0): the next method of dinput.h. Declaration only.
    virtual long __stdcall EnumDevices(unsigned long device_class, int (__stdcall* callback)(const DIDEVICEINSTANCEW*, void*), void* ref, unsigned long flags) = 0;   // slot 4 (+0x10)
#endif
};
#endif
