// CJoystickDX::`scalar deleting destructor'(unsigned int flags) -- this class's vtable (0x0129EA7C), the device (+0xd38) unacquired (COM slot 8), released (slot 2) and cleared when present, then CJoystick's destructor (0x009E4420: its vtable, the maintained-event list) and the flag-tested operator delete
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB7950, length 76 bytes.
// Leaf: ??_GCJoystickDX@@UAEPAXI@Z
// Callees: the device's COM slots, ~CJoystick @ 0x009E4420 (labelled "JoystickGui_Destructor"), operator delete @ 0x00BFE9BC. Vtable slot 9. Shape: the device load before the vtable store, `this` in esi, `ret 4`.
#include "fable_compiler.h"
void __cdecl operator delete(void* block);         // 0x00BFE9BC
// Types that the virtual functions below name (declarations only)
class C2DVector;
class CInputEvent;
class CInputEventScanInfo;
struct IDirectInputDevice8_Retail {              // COM: __stdcall methods, `this` pushed
    virtual long __stdcall QueryInterface(void* iid, void** out);   // slot 0
    virtual unsigned long __stdcall AddRef();                       // slot 1
    virtual unsigned long __stdcall Release();                      // slot 2 (+0x08)
    virtual long __stdcall GetCapabilities(void* caps);             // slot 3
    virtual long __stdcall EnumObjects(void* callback, void* ref, unsigned long flags);   // slot 4
    virtual long __stdcall GetProperty(void* guid, void* header);   // slot 5
    virtual long __stdcall SetProperty(void* guid, void* header);   // slot 6
    virtual long __stdcall Acquire();                               // slot 7 (+0x1c)
    virtual long __stdcall Unacquire();                             // slot 8 (+0x20)
};
class CJoystick { public:                                 // retail layout 0xd18 bytes (vtable 0x0129C0EC)
public:
    class CActiveRumble;
    class CInitRumble;
public:
protected:
    virtual bool EventScanStart(CInputEventScanInfo*, CInputEvent*) const;
    virtual bool EventScanNext(CInputEventScanInfo*, CInputEvent*) const;
    virtual void EventScanEnd(CInputEventScanInfo*) const;
    virtual float GetXAxis() = 0;
    virtual float GetYAxis() = 0;
    virtual float GetXAxis2() = 0;
    virtual float GetYAxis2() = 0;
public:
    virtual void SetAxes(const C2DVector&) = 0;
    virtual long GetJoystickDeviceNumber() const = 0;
    virtual ~CJoystick();
    virtual void Update();
    virtual void UpdateInsertionsAndRemovals(unsigned long, unsigned long);
    virtual bool SetExclusiveMode(bool);
    virtual CJoystick::CActiveRumble* GetRumbleWithID(long) = 0;
    virtual const CJoystick::CActiveRumble* PeekRumbleWithID(long) const = 0;
    virtual void Clear();
    virtual void SetHasInputFocus(bool);
    virtual void AddRumble(long, const CJoystick::CInitRumble&, bool) = 0;
    virtual void ClearAllRumbles() = 0;
    
    unsigned char _body[0xd18 - 4];
};
class CInputManagerDX;
struct CJoystickDX : CJoystick {                   // vtable 0x0129EA7C
    unsigned char               _pad0d18[0x20];    // +0xd18 the axis values and ranges
    IDirectInputDevice8_Retail* DJoystick;         // +0xd38
    bool                        Acquired;          // +0xd3c
    unsigned char               _pad0d3d[3];
    CInputManagerDX*            InputManagerDX;    // +0xd40
protected:
    virtual float GetXAxis();
    virtual float GetYAxis();
    virtual float GetXAxis2();
    virtual float GetYAxis2();
public:
    virtual void SetAxes(const C2DVector&);
    virtual long GetJoystickDeviceNumber() const;
    FABLE_FORCEINLINE virtual ~CJoystickDX()
    {
        if (DJoystick) {
            DJoystick->Unacquire();
            DJoystick->Release();
            DJoystick = 0;
        }
    }
    virtual void Update();
    virtual bool SetExclusiveMode(bool);
    virtual CJoystick::CActiveRumble* GetRumbleWithID(long);
    virtual const CJoystick::CActiveRumble* PeekRumbleWithID(long) const;
    virtual void SetHasInputFocus(bool);
    virtual void AddRumble(long, const CJoystick::CInitRumble&, bool);
    virtual void ClearAllRumbles();

};

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
void* MakeOne_00ab7950()
{
    return new CJoystickDX;
}