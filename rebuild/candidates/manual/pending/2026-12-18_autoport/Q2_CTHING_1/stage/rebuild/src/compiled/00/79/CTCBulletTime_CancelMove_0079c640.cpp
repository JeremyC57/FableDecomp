// CTCBulletTime::CancelMove() -- clears Pausable and removes this bullet-time component from its parent thing
// Leaf: ?CancelMove@CTCBulletTime@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079C640, 18 bytes. Ego_r.pdb / FableWin.pdb ?CancelMove@CTCBulletTime@@QAEXXZ.
// Callee: CThing::RemoveTC(ETCInterfaceType) @ 0x004C9840 (Ego_r + FableWin ?RemoveTC@CThing@@QAEXW4ETCInterfaceType@@@Z) with
//         TCI_BULLET_TIME (146 = 0x92) on ParentThing (+0x04).
// Layout: engine/CTCBulletTime.h (Ego_r.pdb): Pausable +0x54.
// Naming (PLAN7 Q2 class:CThing): was the free stand-in ?fn_0079c640@@YIXPAUCM@@@Z calling ?m@That@@QAEXH@Z; now the PDB member on
//   the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBULLETTIME
#define FABLE_RETAIL_CTCBULLETTIME_MEMBERS
#define FABLE_RETAIL_BED_GLOBAL_UPDATE_PASS29
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCBulletTime.h"

void CTCBulletTime::CancelMove()
{
    Pausable = false;
    GetParentThing().RemoveTC(TCI_BULLET_TIME);
}
