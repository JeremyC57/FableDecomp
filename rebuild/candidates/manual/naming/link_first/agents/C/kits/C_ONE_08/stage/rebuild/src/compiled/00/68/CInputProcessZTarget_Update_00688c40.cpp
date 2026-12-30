// CInputProcessZTarget::Update(CProcessedInput& processed) -- touch the hero creature (player +0x18, 0x00487DC0), count the lock timer (+0x34) down while it is not negative, and when the player interface (+0x24) does not make Z-targeting a toggle (IsToggleZTarget 0x00445B80) and the (1, 2) button query (0x00687D50) does not hold, deactivate the Z-target (0x00688BA0 with the processed input)
// Leaf: ?Update@CInputProcessZTarget@@UAEXAAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00688C40, length 80 bytes.
// The labels "CTCShotDefinitionBase::CanBeHitByMeleeStrike" (0x00445B80) and "CPersistContext::Transfer" (0x00687D50) are propagated. Shape: `test eax,eax ; jl ; dec eax`, `ret 4`.
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_COMBAT_INPUT_PASS26
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_TOGGLE_ZTARGET
#define FABLE_RETAIL_CINPUTPROCESSZTARGET_DEACTIVATEZTARGET_ONE
#define FABLE_RETAIL_PLAYER
#include "engine/CPlayer.h"
#include "engine/CGamePlayerInterface.h"
#include "engine/CInputProcessZTarget.h"

void CInputProcessZTarget::Update(CProcessedInput& processed_input)
{
    MyPlayer->GetPControlledCreature();
    if (DeactivateHoldTimer >= 0)
        --DeactivateHoldTimer;
    if (!PGamePlayerInterface->IsToggleZTarget() && !IsGameActionEventInQueue(GAME_ACTION_LOCK_TARGET, INPUT_BUTTON_TYPE_HELD))
        DeactivateZTarget(processed_input);
}
