// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A40B0.
// Leaf: ?Update@CInputProcessJumpingAndRolling@@UAEXAAVCProcessedInput@@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_COMBAT_INPUT_PASS26
#include "engine/CInputProcessJumpingAndRolling.h"

void CInputProcessJumpingAndRolling::Update(CProcessedInput& processed_input)
{
    if (!IsGameActionEventInQueue(GAME_ACTION_MOVEMENT, INPUT_BUTTON_TYPE_HELD))
        StickPulled = false;
}
