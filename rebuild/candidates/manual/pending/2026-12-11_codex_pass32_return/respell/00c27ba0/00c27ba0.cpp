// Leaf: ?SetGainSendFaders@CSoundPlayParameterOverride@@QAEXGG@Z
// Flags: /O2 /Oy
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::SetGainSendFaders(unsigned short mask, unsigned short value)
{
    WhichGainSendFaders = mask;
    Params.SetGainSendFaders(value);
}
