// CTCPhysicsBase::ResetInterpolation() -- OldPosition = Position, stamp OldPositionLastFrameSet with the current frame, OldMoving = Moving
// Leaf: ?ResetInterpolation@CTCPhysicsBase@@UAEXXZ
// Name: slot 80 of the class table 0x0125D2C4 of CTCPhysicsBase, in the virtual function order of both PDBs (Ego_r.pdb and FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AF790, 59 bytes, thiscall.
// Callees: CTCBase::GetWorld() const 0x00686A70 (its result is not used), CWorld::GetFrame() 0x0049D870 (a static member called through an object).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"

void CTCPhysicsBase::ResetInterpolation()
{
    OldPosition = Position;
    OldPositionLastFrameSet = GetWorld().GetFrame();
    OldMoving = Moving;
}
