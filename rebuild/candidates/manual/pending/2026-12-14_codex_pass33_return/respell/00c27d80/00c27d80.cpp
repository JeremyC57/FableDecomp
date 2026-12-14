// Leaf: ?MergePitchSendFaders@CSoundPlayParameterOverride@@QAEXGG@Z
// Flags: /O2 /Oy /W3
// Descriptive: field positions from libpk shared play parameters and 00C20580.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::MergePitchSendFaders(unsigned short mask,unsigned short value)
{
    mask |= WhichPitchSendFaders;
    unsigned short own=Params.GetPitchSendFaders() & WhichPitchSendFaders;
    own |= mask & value;
    SetPitchSendFaders(mask,own);
}
