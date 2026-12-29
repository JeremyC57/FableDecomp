// CTCTrapBase::ManualActivate() -- makes the trap active (Active, +0x58).
// Leaf: ?ManualActivate@CTCTrapBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00787C07. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTRAPBASE
#include "engine/CRGBColour.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCTrapBase.h"

void CTCTrapBase::ManualActivate()
{
    Active = true;
}
