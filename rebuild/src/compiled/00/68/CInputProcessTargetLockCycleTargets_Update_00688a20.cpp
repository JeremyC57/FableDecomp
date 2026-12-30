// CInputProcessTargetLockCycleTargets::Update(CProcessedInput& processed) -- build a scratch CInputEvent (0x00A04410 / destroyed @ 0x00A03B30); unless the (1, 2) button query (0x00687D50) holds, clear the cycle index (+0x28) and set the target (+0x30) to -1
// Leaf: ?Update@CInputProcessTargetLockCycleTargets@@UAEXAAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00688A20, length 64 bytes.
// The query label "CPersistContext::Transfer<CEngineGraphic>" is propagated. Shape: a 0x34-byte frame for the event, `push 2 ; push 1`, `ret 4`.
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_COMBAT_INPUT_PASS26
#include "engine/CInputEvent.h"
#include "engine/CInputProcessTargetLockCycleTargets.h"

void CInputProcessTargetLockCycleTargets::Update(CProcessedInput& processed_input)
{
    CInputEvent event;
    if (!IsGameActionEventInQueue(GAME_ACTION_LOCK_TARGET, INPUT_BUTTON_TYPE_HELD)) {
        LastButtonPressure = 0.0f;
        ClickAcceptancePulseTimer = -1;
    }
}
