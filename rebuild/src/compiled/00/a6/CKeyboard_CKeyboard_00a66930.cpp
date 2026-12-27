// CKeyboard::CKeyboard(CInputManager& inputManager, bool) -- build the CBaseClassNonCopyable base, default-construct the 256-entry CInputEvent store, create the empty maintained-event list, zero both counters and remember the input manager (the bool is unused in the retail body)
// Leaf: ??0CKeyboard@@QAE@AAVCInputManager@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A66930, 96 bytes, `ret 8`, vtable 0x0129DBA8 (RTTI CKeyboard).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, CInputEvent::CInputEvent @ 0x00A04410 (256 x 0x34,
//   an inline counted loop: CInputEvent has no destructor), malloc @ 0x00BFEA0E (0x40-byte STLport list sentinel).
// Label: the manifest's `NHeroInformationScreens_Keyboard_Constructor` is a guess; FableWin.pdb names
//   `??0CKeyboard@@QAE@AAVCInputManager@@_N@Z`.
// Layout (engine/CKeyboard.h, FABLE_RETAIL_CKEYBOARD; Ego_r.pdb names, 4-byte STLport list): EventStore +0x4, NoStoredEvents +0x3404,
//   NoEventScansRunning +0x3408, MaintainedEventsList +0x340C, InputManager +0x3410 (the PDB's +0x3418 is the 12-byte list).
// Shape: the two counters and the manager pointer are body assignments (NoStoredEvents first), after the member list's inline
//   _List_base ctor (zero store, malloc, self-link, publish).
#include "stlport/fable_containers.h"
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#define FABLE_RETAIL_CKEYBOARD
#include "engine/CKeyboard.h"

CKeyboard::CKeyboard(CInputManager& inputManager, bool)
{
    NoStoredEvents = 0;
    NoEventScansRunning = 0;
    InputManager = &inputManager;
}
