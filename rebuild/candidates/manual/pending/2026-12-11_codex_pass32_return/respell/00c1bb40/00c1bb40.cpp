// Leaf: ?SetPitch@CSoundPlayParameters@@QAEXM@Z
// Flags: /O2 /Oy
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"

void CSoundPlayParameters::SetPitch(float value)
{
    PitchCode = static_cast<unsigned short>(static_cast<long>(value * 100.0f));
}
