// CMouse::CMouse(CInputManager&, bool) -- 256 empty input events, no maintained events, and the manager it belongs to
// Leaf: ??0CMouse@@QAE@AAVCInputManager@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A66F20, 96 bytes; class table 0x0129DBC4.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseClassNonCopyable's constructor 0x0099A2F0, CInputEvent's constructor 0x00A04410 (256 times), malloc 0x00BFEA0E for the empty node of the list.
// Unit: the deleting destructor 0x00A673B0 comes with the class table; its row includes this file.
// Shape: the two counters and the manager are set in the body, NoEventScansRunning first.
#define FABLE_RETAIL_CMOUSE
#include "stlport/fable_containers.h"
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CMouse.h"

CMouse::CMouse(CInputManager& inputManager, bool)
{
    NoEventScansRunning = 0;
    NoStoredEvents = 0;
    InputManager = &inputManager;
}
