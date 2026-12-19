// CInputManager::SetHasInputFocus(bool hasFocus) -- forward the focus change to the mouse (+0x24, slot 14), the keyboard (+0x28, slot 3) and every joystick of the PJoysticks vector (+0x2c, counted pointers, slot 16)
// Leaf: ?SetHasInputFocus@CInputManager@@QAEX_N@Z
// Respell (kit LF2_SYSMGR_1): Ego_r.pdb / FableWin.pdb ?SetHasInputFocus@CInputManager@@QAEX_N@Z (bool; the devices' virtuals are
//   ?SetHasInputFocus@CMouse@@UAEX_N@Z etc.). Was the lane spelling with a long parameter; the pass-through push of the bool is the same bytes (MATCH).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F4E20, length 75 bytes (+ int3 padding). No direct callees (three virtual slots).
// Layout from Ego_r.pdb CInputManager with 12-byte vectors: PMouse +0x24, PKeyboard +0x28, PJoysticks {first +0x2c, last +0x30}.
// The device pointers are scoped_ptr members read through the inline `operator->` (the pointer lands straight in ecx).
// Shape: the argument rides in ebp for the three pushes; the two device pointers are null-tested; the joystick count is a
// signed pointer difference (`sar edi,3`, 8-byte counted pointers) taken once before the loop, while the vector's first
// Ported (LF2_SYSMGR_1) off its local CMouse / CKeyboard / CJoystick / CInputManager models onto the shared headers: engine/CInputManager.h
//   (FABLE_RETAIL_CINPUTMANAGER_DEVICES: PMouse / PKeyboard scoped_ptrs +0x24 / +0x28, PJoysticks vector +0x2c; the opt-in SETHASINPUTFOCUS
//   declaration), engine/CMouse.h slot 14, engine/CKeyboard.h slot 3, engine/CJoystick.h slot 16 (CJOYSTICK_VIRTUALS).
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CINPUTMANAGER_DEVICES
#define FABLE_RETAIL_CINPUTMANAGER_SETHASINPUTFOCUS
#define FABLE_RETAIL_CMOUSE
#define FABLE_RETAIL_CKEYBOARD
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#include "stlport/fable_containers.h"
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CMouse.h"
#include "engine/CKeyboard.h"
#include "engine/CInputManager.h"

void CInputManager::SetHasInputFocus(bool hasFocus)
{
    if (PMouse.get())
        PMouse->SetHasInputFocus(hasFocus);
    if (PKeyboard.get())
        PKeyboard->SetHasInputFocus(hasFocus);
    long count = PJoysticks.size();
    for (long i = 0; i < count; ++i)
        PJoysticks[i]->SetHasInputFocus(hasFocus);
}
