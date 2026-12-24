// CTCPhysicsBase::UpdateOldPos() -- once per world frame, copy Position into OldPosition, remember the frame and copy Moving into OldMoving
// Leaf: ?UpdateOldPos@CTCPhysicsBase@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AF740, 64 bytes, thiscall; slot 96 of six class tables, the class's own 0x0125D2C4 among them.
// Name: Ego_r.pdb and FableWin.pdb. Was "UpdateOldPosition".
// Callees: CTCBase::GetWorld() 0x00686A70 and the static CWorld::GetFrame() 0x0049D870, reached through the GetWorld() expression.
// Shape: `cmp [esi+24h],eax ; je`, the 12-byte copy through `lea` bases, then the one-bit copy OldMoving = Moving
//   (`mov dl,al ; shl dl,1 ; xor ; and dl,2 ; xor`).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CWORLD
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"

void CTCPhysicsBase::UpdateOldPos()
{
    long frame = GetWorld().GetFrame();
    if (OldPositionLastFrameSet != frame) {
        OldPosition = Position;
        OldPositionLastFrameSet = frame;
        OldMoving = Moving;
    }
}
