// NUISystem::CClickable::OnLeftClicked() -- remember the current state, switch to the def's left-clicked state, run the left-click actions, observe the left-release event
// Leaf: ?OnLeftClicked@CClickable@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055AF60, 107 bytes; vtable slot 146 of NUISystem::CClickable (0x0124BD2C; CKeyRedefiner's slot 146 is its forwarder 0x00557850).
// Reads CChangingStateComponent::TargetState (+0x148) into StateBeforeLeftClicked. Callees: CComponent::LoadAndReturnDef (primary slot 108, +0x1b0, a CDefPointer<const CUIDef> returned through the hidden pointer), ChangeState
//   (slot 48), ExecuteActions (slot 131), CObserver::ObserveEvent (slot 3 on the +4 subobject); the def's release when the temporary dies.
// Names (PLAN6 producer P3, kit P3_CLK_1): Ego_r.pdb + FableWin.pdb ?OnLeftClicked@CClickable@NUISystem@@UAEXXZ. Ported onto engine/NUISystem_CClickable.h
//   and engine/NUISystem_CUIDef.h (LeftClickedState +0x20c), as the landed sibling CClickable::GetDataFromDef 0x0055B040; was the row-local model's
//   ?OnLeftClicked@CClickable_Retail@@QAEXXZ.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/NUISystem_CClickable.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/CDefPointer.h"
namespace NUISystem {
void CClickable::OnLeftClicked()
{
    StateBeforeLeftClicked = TargetState;
    ChangeState(LoadAndReturnDef()->LeftClickedState);
    ExecuteActions(PActionsOnLeftClicked);
    ObserveEvent(UI_EVENT_LEFT_MOUSE_RELEASE);
}
}
