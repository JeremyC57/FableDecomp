// dynamic initializer for 'CGameJoystickManager::PClass' (0x013B89A0): the counted pointer's constructor folds to static zero data, so
//   the initializer only registers the destructor thunk 0x01228BF0 (`dynamic atexit destructor for 'CGameJoystickManager::PClass'`) with atexit.
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121A3B0, 12 bytes: push 0x1228bf0 ; call 0x4012bc ; pop ecx ; ret
// Name: Ego_d ?PClass@CGameJoystickManager@@0V?$CCountedPointer@VCGameJoystickManager@@@@A (private static; the binder
//   CGameJoystickManager::Get 0x0049BB90 reads it). P5C_EP_3: was the stand-in CStatic_01228bf0 g_CStatic_01228bf0_01228bf0, whose
//   type hid the destructor; with the real type the TU's `_$E2` is the thunk 0x01228BF0 byte for byte (EP0 screen).
// Layout: engine/CCountedPointer.h (Data +0, Info +4), engine/CGameJoystickManager.h (PClass opt-in).
#include "fable_compiler.h"
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_PCLASS
#include "engine/CCountedPointer.h"
#include "engine/CGameJoystickManager.h"

CCountedPointer<CGameJoystickManager> CGameJoystickManager::PClass;
