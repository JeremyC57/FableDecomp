#ifndef FABLE_ENGINE_CKEYBOARDDX_H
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
