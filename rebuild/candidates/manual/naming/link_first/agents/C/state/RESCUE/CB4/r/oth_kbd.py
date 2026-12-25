import re
K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/O_OTH/'
open(K+'hdr/DirectInputDevice8.h','w').write('''#ifndef FABLE_ENGINE_DIRECTINPUTDEVICE8_H
#define FABLE_ENGINE_DIRECTINPUTDEVICE8_H
// Microsoft DirectX 8 dinput.h (DIRECTINPUT_VERSION 0x0800, Unicode): the COM interfaces and records that the engine's DirectInput devices use, in the order of dinput.h.
struct _GUID;
struct DIDEVCAPS;
struct DIDATAFORMAT;
struct DIDEVICEOBJECTINSTANCEW;
struct DIPROPHEADER { unsigned long dwSize, dwHeaderSize, dwObj, dwHow; };
struct DIPROPDWORD { DIPROPHEADER diph; unsigned long dwData; };
struct DIDEVICEOBJECTDATA;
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
struct IDirectInput8W {
    virtual long __stdcall QueryInterface(const _GUID& riid, void** object) = 0;                       // slot 0
    virtual unsigned long __stdcall AddRef() = 0;                                                      // slot 1
    virtual unsigned long __stdcall Release() = 0;                                                     // slot 2
    virtual long __stdcall CreateDevice(const _GUID& guid, IDirectInputDevice8W** device, void* outer) = 0;   // slot 3 (+0x0c)
};
#endif
''')
open(K+'hdr/CKeyboardDX.h','w').write('''#ifndef FABLE_ENGINE_CKEYBOARDDX_H
#define FABLE_ENGINE_CKEYBOARDDX_H
// Names, types and access from Ego_r.pdb and FableWin.pdb (class record CKeyboardDX : CKeyboard); offsets and the class table 0x0129EA60 (6 slots) from Fable.exe.
// The base ends at +0x3414 in Fable.exe (its STLport list has 4 bytes), 8 bytes before the end in Ego_r.pdb.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#define FABLE_RETAIL_CKEYBOARD
#include "engine/CKeyboard.h"
#include "engine/DirectInputDevice8.h"
class CInputManagerDX;
class CKeyboardDX : public CKeyboard {
public:
    CKeyboardDX(CInputManagerDX& manager, bool exclusive);               // 0x00AB64E0
    virtual ~CKeyboardDX();                                              // slot 0  0x00AB6A50 (??1 0x00AB5FC0)
    virtual bool Update();                                               // slot 1
    virtual bool SetExclusiveMode(bool exclusive);                       // slot 2  0x00AB6450
    virtual void SetHasInputFocus(bool focus);                           // slot 3
    virtual bool GetKeyName(EInputKey key, CWideString& name) const;     // slot 4  0x00AB6180
    virtual bool IsKeyPressed(EInputKey key);                            // slot 5
private:
    CInputManagerDX&      InputManagerDX;                                // +0x3414
    IDirectInputDevice8W* DKeyboard;                                     // +0x3418
    unsigned char         KeyStates[256];                                // +0x341c
    unsigned short        InputKeyToDXKey[122];                          // +0x351c
    bool                  Acquired;                                      // +0x3610
};
FABLE_STATIC_ASSERT(sizeof(CKeyboardDX) == 0x3614);
#endif
''')
p=K+'hdr/CJoystick.h'; t=open(p).read()
if 'CJOYSTICK_TYPED_MEMBERS' not in t:
    i=t.index('public:   // members: flat class of this header'); j=t.index('};\n',i)
    t=t[:i]+'''    CJoystick(CInputManager& manager, bool exclusive);                                                                        // 0x009E43B0
public:
#ifdef FABLE_RETAIL_CJOYSTICK_TYPED_MEMBERS
    // The members with their types (Ego_r.pdb); needs engine/CInputEvent.h, engine/CMaintainedEvent.h and stlport/fable_containers.h before this header.
    CInputEvent    EventStore[64];                           // +0x04
    CInputManager& InputManager;                             // +0xd04
    bool           ExclusiveMode;                            // +0xd08
    std::list<CMaintainedEvent> MaintainedEventsList;        // +0xd0c
#else
    unsigned char  EventStore[0xd00];                        // +0x04 CInputEvent[64]
    CInputManager* InputManager;                             // +0xd04
    bool           ExclusiveMode;                            // +0xd08
    unsigned char  _pad_0xd09[0x3];                          // +0xd09
    unsigned char  MaintainedEventsList[0x4];                // +0xd0c list<CMaintainedEvent>
#endif
    long           NoStoredEvents;                           // +0xd10
    long           NoEventScansRunning;                      // +0xd14
'''+t[j:]; open(p,'w').write(t)
p=K+'hdr/CJoystickDX.h'; t=open(p).read()
if '0x00AB7850' not in t:
    t=t.replace('public:\n    virtual ~CJoystickDX();','public:\n#ifdef FABLE_RETAIL_VT_CJOYSTICKDX\n    CJoystickDX(CInputManagerDX& manager, bool exclusive);   // 0x00AB7850\n#endif\n    virtual ~CJoystickDX();',1); open(p,'w').write(t)
def com(a): return ''.join(l for l in open(K+f'src/{a}.cpp') if l.startswith('//') and not l.startswith('// Unit:') and 'Types that the virtual' not in l)
s=open(K+'src/00ab64e0.cpp').read(); body=s[s.index('\nCKeyboardDX::CKeyboardDX(')+1:].rstrip()+'\n'
b2=body.replace('InputManagerDX(&manager)','InputManagerDX(manager)').replace('DIPROPDWORD_Retail','DIPROPDWORD').replace('DIPROPHEADER_Retail','DIPROPHEADER').replace('SetDataFormat(c_dfDIKeyboard)','SetDataFormat(&c_dfDIKeyboard)').replace('(const GUID_Retail*)1','*(const _GUID*)1')
d=open(K+'src/00ab5fc0.cpp').read()
open(K+'src/00ab5fc0.cpp','w').write(com('00ab5fc0')+'''// Unit: the constructor 0x00AB64E0 stands here too, because Fable.exe has this destructor expanded in the deleting destructor 0x00AB6A50 of the class table 0x0129EA60.
#include <string.h>
#include "engine/CKeyboardDX.h"
class CInputManager {};
class CInputManagerDX : public CInputManager {
public:
    unsigned char   _pad00[0x80];
    IDirectInput8W* DInput;                                  // +0x80
};
extern "C" const _GUID GUID_SysKeyboard;                     // 0x012ACA94
extern "C" const DIDATAFORMAT c_dfDIKeyboard;                // 0x012AE004

'''+b2+'\n'+d[d.rindex('CKeyboardDX::~CKeyboardDX()'):])
