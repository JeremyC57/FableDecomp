// Leaf: ?OverrideInterruptable@CEventPlayOptions@LHA@@QAEX_N@Z
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_PARAMSETTERS
#include "engine/LHA_CEventPlayOptions.h"

void LHA::CEventPlayOptions::OverrideInterruptable(bool value)
{
    WhichParams |= 0x80;
    Params.Interruptable = value;
}
