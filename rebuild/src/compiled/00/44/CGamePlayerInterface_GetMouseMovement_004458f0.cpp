// CGamePlayerInterface::GetMouseMovement(const CInputEvent& event) const -- the event's mouse movement on the screen: X and the negated Y
// Leaf: ?GetMouseMovement@CGamePlayerInterface@@QBE?AVC2DVector@@ABVCInputEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004458F0, 40 bytes (`ret 8`: the hidden result, then the event). `this` is unused.
// Callee: CInputEvent::GetMouseMovement 0x00A043D0 (C3DVector by hidden result). Caller: CInputProcessGameBase::GetMouseMovement 0x00687D20.
#define FABLE_RETAIL_CINPUTEVENT_GETMOUSEMOVEMENT
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_GETMOUSEMOVEMENT_ONE
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
#include "engine/CGamePlayerInterface.h"

C2DVector CGamePlayerInterface::GetMouseMovement(const CInputEvent& event) const
{
    C3DVector movement = event.GetMouseMovement();
    return C2DVector(movement.X, -movement.Y);
}
