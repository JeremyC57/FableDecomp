// Leaf: ?MergeGainSendFaders@CSoundPlayParameterOverride@@QAEXGG@Z
// Flags: /O2 /Oy /W3
// Descriptive: field positions from libpk shared play parameters and 00C20580.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::MergeGainSendFaders(unsigned short mask,unsigned short value)
{
    mask |= WhichGainSendFaders;
    unsigned short own=Params.GetGainSendFaders() & WhichGainSendFaders;
    own |= mask & value;
    SetGainSendFaders(mask,own);
}
