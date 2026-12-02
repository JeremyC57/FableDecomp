// Leaf: ?OverrideLoopCount@CEventPlayOptions@LHA@@QAEXH@Z
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_PARAMSETTERS
#include "engine/LHA_CEventPlayOptions.h"

void LHA::CEventPlayOptions::OverrideLoopCount(int value)
{
    WhichParams |= 0x20;
    Params.LoopCount = value;
}
