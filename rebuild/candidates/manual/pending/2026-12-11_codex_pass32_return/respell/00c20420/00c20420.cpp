// Leaf: ?SetProbability@CSoundPlayParameterOverride@@QAEXM@Z
// Flags: /O2 /Oy
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::SetProbability(float value)
{
    Params.SetProbability(value);
    WhichParams |= 0x200;
}
