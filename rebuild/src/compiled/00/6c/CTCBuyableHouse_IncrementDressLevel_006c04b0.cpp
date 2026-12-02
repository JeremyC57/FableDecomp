// CTCBuyableHouse::IncrementDressLevel() -- set the house up at the next dressing level, then record the frame so FrameUpdate checks
// at once whether anything needs creating
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C04B0.
// Leaf: ?IncrementDressLevel@CTCBuyableHouse@@QAEXXZ
// Callees: CTCBuyableHouse::SetupDressingAtLevel(long) @ 0x006C0330 (Ego_r.pdb / FableWin.pdb ?SetupDressingAtLevel@CTCBuyableHouse@@QAEXJ@Z,
// public) with CurrentDressLevel + 1 (+0x1C), then CWorld::GetFrame @ 0x0049D870 stored to FrameToNextCheckIfWeNeedToCreateAnything
// (+0x34). wfr3 C05: the free stand-in CTCBuyableHouse_IncrementDressLevel and its CTCBuyableHouse_Methods::SetDressLevel(int) callee
// moved onto engine/CTCBuyableHouse.h (FRAMEUPDATE: the members and SetupDressingAtLevel; RECEIVEDCONFIRMATION: IncrementDressLevel).
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBUYABLEHOUSE
#define FABLE_RETAIL_CTCBUYABLEHOUSE_FRAMEUPDATE
#define FABLE_RETAIL_CTCBUYABLEHOUSE_RECEIVEDCONFIRMATION
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBuyableHouse.h"
#include "engine/CWorld.h"

void CTCBuyableHouse::IncrementDressLevel()
{
    SetupDressingAtLevel(CurrentDressLevel + 1);
    FrameToNextCheckIfWeNeedToCreateAnything = CWorld::GetFrame();
}
