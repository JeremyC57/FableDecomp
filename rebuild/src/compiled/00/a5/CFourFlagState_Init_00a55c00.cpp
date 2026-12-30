// COpenCloseHelper::InitOpened() -- the state of an open lid: Opened set, the other three flags cleared
// Leaf: ?InitOpened@COpenCloseHelper@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A55C00.
// Members: the class records of Ego_r.pdb and FableWin.pdb (engine/CTCChest.h).
#define FABLE_RETAIL_VT_CTCCHEST
#include "engine/CTCChest.h"

void COpenCloseHelper::InitOpened()
{
    Opened = true;
    Closed = false;
    Opening = false;
    Closing = false;
}
