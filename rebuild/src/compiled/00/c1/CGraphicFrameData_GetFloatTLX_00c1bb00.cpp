// Leaf: ?GetProbability@CSoundPlayParameters@@QBEMXZ
// Flags: /O2 /Oy
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"

float CSoundPlayParameters::GetProbability() const
{
    return ProbabilityCode * (1.0f / 65535.0f);
}
