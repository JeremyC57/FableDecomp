// CInputProcessGameBase::GetMouseMovement(const CInputEvent& event) const -- the event's mouse movement, asked from the player interface
// Leaf: ?GetMouseMovement@CInputProcessGameBase@@QBE?AVC2DVector@@ABVCInputEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00687D20, 25 bytes (`ret 8`: the hidden result, then the event).
// Identity: Ego_r.pdb and FableWin.pdb. Callee: CGamePlayerInterface::GetMouseMovement 0x004458F0. Caller: CInputProcessMain::ProcessInput 0x00687FD0.
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_INPUTPROCESS_MOVEMENT
#define FABLE_RETAIL_INPUTPROCESS_GETMOUSEMOVEMENT_DECL
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_GETMOUSEMOVEMENT_ONE
#include "engine/C2DVector.h"
#include "engine/EGameAction.h"
#include "engine/CInputEvent.h"
#include "engine/CInputProcessGameBase.h"
#include "engine/CGamePlayerInterface.h"

C2DVector CInputProcessGameBase::GetMouseMovement(const CInputEvent& event) const
{
    return PGamePlayerInterface->GetMouseMovement(event);
}
