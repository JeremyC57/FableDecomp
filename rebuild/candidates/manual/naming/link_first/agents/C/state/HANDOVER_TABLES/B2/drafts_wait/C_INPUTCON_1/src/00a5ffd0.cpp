// CInputManagerDX::~CInputManagerDX() -- ends the mouse, the keyboard and the joysticks, then lets DirectInput go
// Leaf: ??1CInputManagerDX@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5FFD0, 119 bytes; class table 0x0129D620.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Flags: /Gr
// Callees: slot 0 of the mouse and of the keyboard, STLport's __copy 0x00A5FDA0 and __destroy_aux 0x009F6750 for CCountedPointer<CJoystick>, slot 2 (Release) of the
//   DirectInput object, CInputManager's destructor 0x009F5C80.
// Shape: scoped_ptr::reset clears the member before it tests the old pointer; vector::clear is erase(begin(), end()).
// Flag: Fable.exe passes the two pointers of __destroy_aux in ecx and edx and the tag on the stack, and its code at 0x009F6750 reads them there. STLport declares no
//   calling convention for this function, so the file was compiled with /Gr.
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#define FABLE_RETAIL_CMOUSE
#define FABLE_RETAIL_CKEYBOARD
#define FABLE_RETAIL_CINPUTMANAGER_DEVICES
#include "engine/CInputEvent.h"
#include "engine/CMouseDX.h"
#include "engine/CKeyboard.h"
#include "engine/CInputManagerDX.h"
struct IDirectInput8W {                             // the DirectInput 8 interface, its first three functions
    virtual long __stdcall QueryInterface(const void* iid, void** out);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

CInputManagerDX::~CInputManagerDX()
{
    PMouse.reset();
    PKeyboard.reset();
    PJoysticks.clear();
    if (DInput)
        DInput->Release();
}
